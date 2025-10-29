CXX = clang++
CXXFLAGS = -std=c++23 -Iinclude
DEBUGFLAGS = -g -DDEBUG
LDFLAGS = -lglfw -lvulkan -ldl -lpthread -lX11 -lXxf86vm -lXrandr -lXi

TARGET = KneTest
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
SRC_DIR = src

SRC = $(wildcard $(SRC_DIR)/*.cpp)
OBJ = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRC))
BIN = $(BUILD_DIR)/$(TARGET)


all: $(BIN)

$(BIN): $(OBJ)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(DEBUGFLAGS) -c $< -o $@

.PHONY: test clean

test: $(BIN)
	./$<

clean:
	rm -rf $(BUILD_DIR)

