CC = gcc
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -fPIC $(shell pkg-config --cflags sfml-graphics sfml-window sfml-system)
LDFLAGS = -shared
LDLIBS = $(shell pkg-config --libs sfml-graphics sfml-window sfml-system)

TARGET = libckengine.so

SRCS = src/engine.cpp src/physics.cpp src/filesystem.cpp src/graphics.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@echo "  LD      $@"
	@$(CXX) $(LDFLAGS) -o $@ $(OBJS) $(LDLIBS)

%.o: %.cpp
	@echo "  CXX     $@"
	@$(CXX) $(CXXFLAGS) -Iinclude -Isrc -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
