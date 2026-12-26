// src/ConnectionManager.cpp
#include "../header/ConnectionManager.h"
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <sstream>

ConnectionManager::ConnectionManager(int port, SensorData& sensor_data)
    : port(port), sensor_data(sensor_data) {}

void ConnectionManager::run() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        std::cerr << "Connection Manager: Failed to create socket\n";
        std::cerr.flush();
        return;
    }

    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        std::cerr << "Connection Manager: Failed to set socket options\n";
        std::cerr.flush();
        close(server_fd);
        return;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Connection Manager: Failed to bind to port " << port << "\n";
        std::cerr.flush();
        close(server_fd);
        return;
    }

    if (listen(server_fd, 5) < 0) {
        std::cerr << "Connection Manager: Failed to listen\n";
        std::cerr.flush();
        close(server_fd);
        return;
    }

    std::cout << "Connection Manager: Listening on port " << port << "\n";
    std::cout.flush();

    while (true) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd < 0) {
            std::cerr << "Connection Manager: Failed to accept connection\n";
            std::cerr.flush();
            continue;
        }

        std::cout << "Connection Manager: New connection accepted\n";
        std::cout.flush();

        // TCP is a byte stream: one read() can hold part of a message or several
        // messages, so collect bytes and handle one line at a time.
        std::string pending;
        while (true) {
            char buffer[256];
            ssize_t n = read(client_fd, buffer, sizeof(buffer));
            if (n <= 0) {
                std::cout << "Connection Manager: Connection closed by client\n";
                std::cout.flush();
                break;
            }
            pending.append(buffer, static_cast<size_t>(n));

            size_t end;
            while ((end = pending.find('\n')) != std::string::npos) {
                handleMessage(pending.substr(0, end));
                pending.erase(0, end + 1);
            }

            if (pending.size() > MAX_MESSAGE_LENGTH) {
                std::cerr << "Connection Manager: Message too long, closing connection\n";
                std::cerr.flush();
                break;
            }
        }

        close(client_fd);
    }

    close(server_fd);
}

// Parses one message such as "ID:2,Temp:18.31" and stores the reading.
void ConnectionManager::handleMessage(const std::string& data) {
    std::cout << "Connection Manager: Received data: " << data << "\n";
    std::cout.flush();

    std::stringstream ss(data);
    std::string id_part, temp_part;
    std::getline(ss, id_part, ',');
    std::getline(ss, temp_part, ',');

    if (id_part.compare(0, 3, "ID:") != 0 || temp_part.compare(0, 5, "Temp:") != 0) {
        std::cerr << "Connection Manager: Invalid message: " << data << "\n";
        std::cerr.flush();
        return;
    }

    try {
        int id = std::stoi(id_part.substr(3));
        double temp = std::stod(temp_part.substr(5));
        sensor_data.addReading(id, temp);
    } catch (const std::exception&) {
        std::cerr << "Connection Manager: Invalid number in message: " << data << "\n";
        std::cerr.flush();
    }
}
