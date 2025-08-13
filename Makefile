CXX = g++
CXXFLAGS = -std=c++17 -I./include -O2
SRC = src/main.cpp src/PTZController.cpp
TARGET = build/eagle-pi

all:
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -rf build/*
