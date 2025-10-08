CXX = clang++
CXXFLAGS = -std=c++23 -O2 -g

SRC = main.cpp kne_window.cpp first_app.cpp 
BUILD_DIR = build
TARGET = $(BUILD_DIR)/app

LDFLAGS = -lglfw -lvulkan -ldl -lpthread -lX11 -lXxf86vm -lXrandr -lXi

all: $(TARGET)

$(TARGET): $(SRC)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $(SRC) $(LDFLAGS)

.PHONY: all test clean

test: all
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)
