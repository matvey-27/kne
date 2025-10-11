CXX = clang++
CXXFLAGS = -std=c++23 -O2
DEBUGFLAGS = -g -DDEBUG -DENABLE_VALIDATION_LAYERS
LDFLAGS = -lglfw -lvulkan -ldl -lpthread -lX11 -lXxf86vm -lXrandr -lXi

SRC = kne_window.cpp kne_vkcore.cpp kne_vkswapchain.cpp kne_vkpipeline.cpp kne_vkcommandmanager.cpp kne_vksyncmanager.cpp main.cpp
HEADERS = kne_window.hpp kne_vkcore.hpp kne_vkswapchain.cpp kne_vkpipeline.hpp
BUILD_DIR = build
TARGET = $(BUILD_DIR)/app


OBJS = $(patsubst %.cpp, $(BUILD_DIR)/%.o, $(SRC))

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(@D)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

$(BUILD_DIR)/%.o: %.cpp $(HEADERS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(DEBUGFLAGS) -c $< -o $@

test: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)
