# Name: Abdullah Albadry
# Student Number: 23450914
# I, Abdullah Albadry, acknowledge all of DCU's Academic Integrity Policies.

# Variables
CC = gcc
CFLAGS = -Wall
BIN_DIR = ../bin
TARGET = $(BIN_DIR)/customshell
LINK = customshell
SRC = customshell.c utility.c
HEADERS = customshell.h

# Default target
all: $(TARGET) link

# Build target
$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

# Create a symbolic link in the src directory
link: $(TARGET)
	ln -sf $(TARGET) $(LINK)

# Clean rule
clean:
	rm -f $(TARGET) $(LINK)
