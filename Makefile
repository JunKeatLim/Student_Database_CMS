# Compiler and flags
CC = gcc  # Compiler
CFLAGS = -Wall -Wextra -g # Compiler flags

# Automatically include all .c files
SRCS = $(wildcard *.c) # List of source files
OBJS = $(SRCS:.c=.o) # List of Object files

TARGET = myapp # name of the final executable

# Default target
all: $(TARGET)

# Link object files to create executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile .c files into .o files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean compiled files
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean



