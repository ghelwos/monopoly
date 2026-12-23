TARGET := monopoly

SRC_DIR := src
HEAD_DIR := head
BIN_DIR := bin

CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
CPPFLAGS := -I$(HEAD_DIR)

SRCS := $(wildcard $(SRC_DIR)/*.cpp)

OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BIN_DIR)/%.o,$(SRCS))

EXEC := $(BIN_DIR)/$(TARGET)

all: $(EXEC)

$(EXEC): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@

$(BIN_DIR)/%.o: $(SRC_DIR)/%.cpp $(wildcard $(HEAD_DIR)/*.h)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -rf $(BIN_DIR)

.PHONY: all clean