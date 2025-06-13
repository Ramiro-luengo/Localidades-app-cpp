# Compiler and flags
CXX = g++
CXXFLAGS = -g -std=c++20 -lstdc++

# Paths
SRC_DIR = .
TESTS_DIR = tests
BUILD_DIR = build
TARGET = programa.exe
TEST_TARGET = test.exe

# Main del programa (se excluye en tests)
MAIN_SOURCE = $(SRC_DIR)/main.cpp

# Archivos fuente del programa (sin test ni main)
NON_MAIN_SOURCES = $(shell find $(SRC_DIR) -name "*.cpp" ! -name "main.cpp" | sed 's|^\./||')
PROGRAM_SOURCES = $(NON_MAIN_SOURCES) $(MAIN_SOURCE)
PROGRAM_OBJECTS = $(patsubst %.cpp, $(BUILD_DIR)/%.o, $(PROGRAM_SOURCES))

# Archivos fuente de tests (usa fuentes comunes + tests/)
TEST_SOURCES = $(NON_MAIN_SOURCES) $(shell find $(TESTS_DIR) -name "*.cpp" | sed 's|^\./||')
TEST_OBJECTS = $(patsubst %.cpp, $(BUILD_DIR)/%.o, $(TEST_SOURCES))

# Default target
all: $(TARGET)
# Link all object files to create the executable
$(TARGET): $(PROGRAM_OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile .cpp files to .o files in the build directory
$(BUILD_DIR)/%.o: %.cpp | prepare_build
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: $(OBJECTS) $(TEST_OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TEST_TARGET) $^
	./$(TEST_TARGET)

# Ensure the build directory exists
prepare_build:
	mkdir -p $(BUILD_DIR)

# Clean up build artifacts
clean:
	rm -rf $(BUILD_DIR) $(TARGET) $(TEST_TARGET)