CC = gcc
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -fPIC
LDFLAGS = -shared

TARGET = libckengine.so

SRCS = src/engine.cpp src/physics.cpp src/filesystem.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@echo "  LD      $@"
	@$(CXX) $(LDFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	@echo "  CXX     $@"
	@$(CXX) $(CXXFLAGS) -Iinclude -Isrc -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
