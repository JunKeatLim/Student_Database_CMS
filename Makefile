# Compiler and flags
CC = gcc  # Compiler
CFLAGS = -Wall -Wextra -g -I includes # Compiler flags

# Automatically include all .c files
SRCS = $(wildcard src/*.c) # List of source files
OBJS = $(patsubst src/%.c, build/%.o, $(SRCS)) # List of Object files

TARGET = myapp # name of the final executable

# Default target
all: $(TARGET)

# Link object files to create executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

# Ensure build directory exists
build:
	mkdir -p build

# Compile .c files into .o files
build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

# Clean compiled files
clean:
	rm -rf build $(TARGET)

.PHONY: all clean



