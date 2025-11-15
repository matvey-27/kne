CXX = clang++
CXXFLAGS = -std=c++23 -Iinclude
DEBUGFLAGS = -g -DDEBUG
LDFLAGS = -lglfw -lvulkan -ldl -lpthread -lX11 -lXxf86vm -lXrandr -lXi

TARGET = KneTest
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
SRC_DIR = src

VULKAN_SRC = $(SRC_DIR)/kne_vulkan/kne_vkcommandmanager.cpp \
             $(SRC_DIR)/kne_vulkan/kne_vkcore.cpp \
             $(SRC_DIR)/kne_vulkan/kne_vkpipeline.cpp \
             $(SRC_DIR)/kne_vulkan/kne_vkswapchain.cpp \
             $(SRC_DIR)/kne_vulkan/kne_vksyncmanager.cpp \
             $(SRC_DIR)/kne_vulkan/kne_vkbuffermanager.cpp \


MAIN_SRC = $(SRC_DIR)/kne_vkrender.cpp \
           $(SRC_DIR)/kne_window.cpp \
           $(SRC_DIR)/main.cpp

SRC = $(VULKAN_SRC) $(MAIN_SRC)
OBJ = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRC))
BIN = $(BUILD_DIR)/$(TARGET)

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

.PHONY: test clean all shaders

test: $(BIN)
	./$(BIN)

clean:
	rm -rf $(BUILD_DIR)
