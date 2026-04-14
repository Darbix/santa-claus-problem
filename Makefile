##########################################
# Makefile
# Author: David Kedra, xkedra00, FIT VUT
# IOS Project 2
##########################################

CC=gcc
CFLAGS=-std=gnu99 -Wall -Wextra -Werror -pedantic -pthread -Iinclude
SRCS=$(wildcard src/*.c)
HDRS=$(wildcard include/*.h)
OBJS=$(patsubst src/%.c, build/%.o, $(SRCS))
TARGET=main

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

build/%.o: src/%.c $(HDRS)
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean

clean:
	rm -rf build $(TARGET)

