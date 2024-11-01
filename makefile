# Compiler and flags
CXX = g++
CXXFLAGS = -g -std=c++20 -lstdc++

# Project structure
SRC_DIR = .
UTILS_DIR = utils
MODELS_DIR = models
SERVER_DIR = server
BUILD_DIR = build
TARGET = programa.exe

# Find all .cpp files in SRC_DIR and UTILS_DIR
# SOURCES = $(wildcard $(SRC_DIR)/*.cpp $(UTILS_DIR)/*.cpp $(SERVER_DIR)/*.cpp $(MODELS_DIR)/*.cpp)
SOURCES = $(shell find . -name "*.cpp")

# Convert source file paths to object file paths within the build directory
OBJECTS = $(patsubst %.cpp, $(BUILD_DIR)/%.o, $(SOURCES))

# Default target
all: $(TARGET)

# Link all object files to create the executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile .cpp files to .o files in the build directory
$(BUILD_DIR)/%.o: %.cpp | prepare_build
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Ensure the build directory exists
prepare_build:
	mkdir -p $(BUILD_DIR)

# Clean up build artifacts
clean:
	rm -rf $(BUILD_DIR) $(TARGET)