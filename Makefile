# variables
CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=gnu23
BUILD_DIR = Build
SRC_DIR = source
SRC = $(SRC_DIR)/main.c
TARGET = $(BUILD_DIR)/fil_exp

# targets
all : $(TARGET)

debug : DEBUG_FLAGS = -g
debug : $(TARGET)

$(TARGET) : $(SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) $(SRC) -o $(TARGET)

$(BUILD_DIR) :
	mkdir -p $(BUILD_DIR)

clean :
	rm -vr $(BUILD_DIR)

.PHONY: all debug clean
