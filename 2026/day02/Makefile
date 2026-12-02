SHELL := bash
.ONESHELL:
.SHELLFLAGS := -eu -o pipefail -c
.DELETE_ON_ERROR:
MAKEFLAGS += --warn-undefined-variables
MAKEFLAGS += --no-builtin-rules

CC := gcc
CFLAGS := -Wall -Wextra -g -O2

MAIN := main
SOURCES_MAIN := main.c
OBJECTS_MAIN := $(SOURCES_MAIN:.c=.o)

.PHONY: all clean

all: $(MAIN)

$(MAIN): $(OBJECTS_MAIN)
	$(CC) $(CFLAGS) $(OBJECTS_MAIN) -o $(MAIN) -lm

%.o: %.c 
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS_MAIN) $(MAIN)
