# Sensor Gateway

A multi-threaded gateway in C++ that receives temperature readings from sensor nodes over TCP, checks them against limits and stores them in SQLite.

This is the final assignment of the course. The full requirements are in [Final_assignment.pdf](Final_assignment.pdf).

## How it works

```mermaid
flowchart LR
    N1["sensor_node"] -->|TCP| C["ConnectionManager<br/>thread"]
    C --> S[("SensorData<br/>shared, mutex")]
    S --> D["DataManager<br/>thread"]
    S --> T["StorageManager<br/>thread"]
    T --> Q[("SQLite")]
```

| Part | Job |
|---|---|
| `Gateway` | Forks the log process, then starts and joins the three threads |
| `ConnectionManager` | Accepts TCP connections and parses one message per line, such as `ID:2,Temp:18.31` |
| `SensorData` | Holds the readings of up to 10 sensors (IDs 0 to 9), protected by a mutex |
| `DataManager` | Every 5 seconds, computes the average of the new readings and reports "Too hot" (over 30 °C) or "Too cold" (under 10 °C) |
| `StorageManager` | Every 5 seconds, writes new readings to `sensor_data.db` |
| `SensorNode` | Test client that sends 20 random temperatures |

## Build and run

You need a C++17 compiler, `make` and SQLite (`sudo apt install g++ make libsqlite3-dev`).

```sh
make
./bin/gateway 1234        # terminal 1
./bin/sensor_node 2       # terminal 2, sensor ID 2
```

`sensor_node` always connects to `127.0.0.1:1234`. Check the stored data with:

```sh
sqlite3 sensor_data.db "SELECT * FROM sensor_readings;"
```

## Known limitations

- The gateway serves one sensor node at a time.
- Readings stay in memory until the gateway stops, so memory use grows over time.
- The log process only prints a counter. `LogProcess` (logging through a FIFO) is written but not connected yet.
