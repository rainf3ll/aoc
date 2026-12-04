SHELL := bash
.ONESHELL:
.SHELLFLAGS := -eu -o pipefail -c
.DELETE_ON_ERROR:
MAKEFLAGS += --warn-undefined-variables
MAKEFLAGS += --no-builtin-rules

CXX := g++
CXXFLAGS := -std=c++23 -Wall -Wextra -O2

MAIN := main
SOURCES_MAIN := main.cpp
OBJECTS_MAIN := $(SOURCES_MAIN:.cpp=.o)

.PHONY: all clean

all: $(MAIN)

$(MAIN): $(OBJECTS_MAIN)
	$(CXX) $(CXXFLAGS) $(OBJECTS_MAIN) -o $(MAIN) 

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS_MAIN) $(MAIN)
