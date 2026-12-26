CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -g
LDLIBS   := -pthread -lsqlite3

GATEWAY_SRCS := src/Gateway.cpp src/SensorData.cpp src/ConnectionManager.cpp \
                src/DataManager.cpp src/StorageManager.cpp

all: bin/gateway bin/sensor_node

bin/gateway: $(GATEWAY_SRCS) $(wildcard header/*.h) | bin
	$(CXX) $(CXXFLAGS) $(GATEWAY_SRCS) -o $@ $(LDLIBS)

bin/sensor_node: src/SensorNode.cpp | bin
	$(CXX) $(CXXFLAGS) $< -o $@

bin:
	mkdir -p $@

clean:
	rm -rf bin

.PHONY: all clean
