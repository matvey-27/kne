CXX = clang++
CXXFLAGS = -std=c++23 -O2

SRC = kne_device.cpp kne_window.cpp kne_pipeline.cpp first_app.cpp main.cpp
HEDERS = kne_window.hpp kne_pipeline.hpp first_app.hpp kne_device.hpp
BUILD_DIR = build
TARGET = $(BUILD_DIR)/app

LDFLAGS = -lglfw -lvulkan -ldl -lpthread -lX11 -lXxf86vm -lXrandr -lXi 
DEBUGFLAGS = -DDEBUG -g

all: $(TARGET)

$(TARGET): $(SRC) $(HEDERS)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(DEBUGFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

.PHONY: all test clean

test: all
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)
