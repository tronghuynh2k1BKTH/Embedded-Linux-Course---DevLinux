// header/ConnectionManager.h
#ifndef CONNECTION_MANAGER_H
#define CONNECTION_MANAGER_H

#include <cstddef>
#include <string>
#include "SensorData.h"

class ConnectionManager {
public:
    ConnectionManager(int port, SensorData& sensor_data); // Thêm port
    void run();

private:
    static constexpr std::size_t MAX_MESSAGE_LENGTH = 1024;

    void handleMessage(const std::string& data);

    int port;
    SensorData& sensor_data;
};

#endif
