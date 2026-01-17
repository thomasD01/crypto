BUILD_DIR := build
SRC_DIR := src
BIN_DIR := bin

CXX := g++
CXXFLAGS := -Wall -Wextra -O0 -g -I$(SRC_DIR)/include
LDFLAGS :=

SRCS := $(shell find src -name "*.cpp")
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
TARGET := $(BIN_DIR)/my_program

.PHONY: all clean

all: $(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(LDFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)
