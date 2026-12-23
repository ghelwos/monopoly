TARGET := monopoly

SRC_DIR := src
HEAD_DIR := head
BIN_DIR := bin
OBJ_DIR := obj

CXX := clang++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -Wno-unused-variable
CPPFLAGS := -I$(HEAD_DIR)

SRCS := $(wildcard $(SRC_DIR)/*.cpp)

OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))

EXEC := $(BIN_DIR)/$(TARGET)

all: $(EXEC)

$(EXEC): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(wildcard $(HEAD_DIR)/*.h) $(wildcard $(HEAD_DIR)/*.hpp)
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -rf $(BIN_DIR)/* $(OBJ_DIR)/*

run: $(EXEC)
	./$(EXEC) res/monopoly.csv

.PHONY: all clean run

