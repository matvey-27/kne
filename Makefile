CXX = clang++
CXXFLAGS = -std=c++23 -Iinclude
DEBUGFLAGS = -g -DDEBUG
LDFLAGS = -lglfw -lvulkan -ldl -lpthread -lX11 -lXxf86vm -lXrandr -lXi

TARGET = app
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
SRC_DIR = src

VULKAN_SRC = $(SRC_DIR)/kne_vulkan/*.cpp
MAIN_SRC =	$(SRC_DIR)/*.cpp

SRC = $(VULKAN_SRC) $(MAIN_SRC)
OBJ = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRC))
BIN = $(BUILD_DIR)/$(TARGET)

FORMAT_TARGETS = $(SRC) ./include/*.hpp ./include/kne_vulkan/*.hpp
CLANG_FORMAT = clang-format

.PHONY: all test clean shaders format format-check

all: $(BIN) shaders

$(BIN): $(OBJ)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(DEBUGFLAGS) -c $< -o $@

shaders: $(BUILD_DIR)/shaders/frag.spv $(BUILD_DIR)/shaders/vert.spv

$(BUILD_DIR)/shaders/frag.spv: shaders/frag.spv
	@mkdir -p $(BUILD_DIR)/shaders
	cp $< $@

$(BUILD_DIR)/shaders/vert.spv: shaders/vert.spv
	@mkdir -p $(BUILD_DIR)/shaders
	cp $< $@

format:
	$(CLANG_FORMAT) -i $(FORMAT_TARGETS)
	@echo "✓ Code formatted"

format-check:
	$(CLANG_FORMAT) --dry-run --Werror $(FORMAT_TARGETS)
	@echo "✓ Code formatting is correct"

format-list:
	@echo "Files to format:"
	@echo $(FORMAT_TARGETS) | tr ' ' '\n'

test: $(BIN)
	./$(BIN)

clean:
	rm -rf $(BUILD_DIR)
