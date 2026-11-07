# Makefile for Unix (Linux / macOS). Usage:  make   |   make run   |   make clean
CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -MMD -MP
TARGET   = students

SRC = $(wildcard *.cpp)
OBJ = $(patsubst %.cpp,build/%.o,$(SRC))

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET)

build/%.o: %.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build $(TARGET)

-include $(OBJ:.o=.d)

.PHONY: all run clean
