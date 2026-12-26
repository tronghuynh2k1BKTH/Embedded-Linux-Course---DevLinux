// src/DataManager.cpp
#include "../header/DataManager.h"
#include <iostream>
#include <unistd.h>
#include <numeric>
#include <vector>

DataManager::DataManager(SensorData& sensor_data) : sensor_data(sensor_data) {}

void DataManager::run() {
    // First reading not analysed yet, per sensor. StorageManager owns the
    // "valid" flag, so both threads see every reading.
    std::vector<size_t> next(10, 0);

    while (true) {
        for (int id = 0; id < 10; id++) {
            SensorReading reading = sensor_data.getReading(id);
            size_t count = reading.temperatures.size();

            if (next[id] == count) {
                continue;
            }

            double sum = std::accumulate(reading.temperatures.begin() + next[id],
                                         reading.temperatures.end(), 0.0);
            size_t valid_count = count - next[id];
            next[id] = count;

            double avg_temp = sum / valid_count;
            std::cout << "Data Manager: Sensor ID: " << id << ", Average Temp: " << avg_temp << "\n";
            std::cout.flush();

            if (avg_temp > 30.0) {
                std::cout << "Data Manager: Sensor ID: " << id << " - Too hot\n";
                std::cout.flush();
            } else if (avg_temp < 10.0) {
                std::cout << "Data Manager: Sensor ID: " << id << " - Too cold\n";
                std::cout.flush();
            }
        }

        sleep(5);
    }
}
