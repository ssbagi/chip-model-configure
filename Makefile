CXX ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic
BUILD_DIR := build
BINARY := $(BUILD_DIR)/chip_simulator
SOURCES := main.cpp $(wildcard CPU/*.cpp DDR/*.cpp Camera/*.cpp Video/*.cpp GPU/*.cpp PCIE/*.cpp NSP/*.cpp Audio/*.cpp DSP/*.cpp)
HEADERS := subsystem_configs.hpp
CHIP ?=

.PHONY: all run clean

all: $(BINARY)

$(BINARY): $(SOURCES) $(HEADERS)
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(BINARY)

run: $(BINARY)
	./$(BINARY) $(CHIP)

clean:
	rm -f $(BINARY)
