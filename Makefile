CXX = g++

COMMON_FLAGS = -std=c++20 -m64 -Wall -Iinclude
DEBUG_FLAGS = $(COMMON_FLAGS) -g
RELEASE_FLAGS = $(COMMON_FLAGS) -O3

DIR ?= debug
CXXFLAGS ?= $(DEBUG_FLAGS)

SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:.cpp=.o)

all: bin/$(DIR)/main clean

debug:
	$(MAKE) DIR=debug CXXFLAGS="$(DEBUG_FLAGS)" run

release:
	$(MAKE) DIR=release CXXFLAGS="$(RELEASE_FLAGS)" run

bin/$(DIR)/main: $(OBJ)
	mkdir -p bin/$(DIR)
	$(CXX) $(OBJ) -o $@

%.o: %.cpp
	$(CXX) -c $< -o $@ $(CXXFLAGS)

run: all
	./bin/$(DIR)/main

clean:
	rm -f src/*.o
