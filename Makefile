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
	./bin/$(DIR)/main -b 09/03/2012 21:03:54 -e 27/12/2026 12:45:03

clean:
	rm -f src/*.o
