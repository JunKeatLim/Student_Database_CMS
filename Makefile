# Compiler and flags
CC = gcc  # Compiler
CFLAGS = -Wall -Wextra -g -I includes # Compiler flags

# Proj structure
SRC_DIR = src
BUILD_DIR = build
TARGET = myapp # name of the final executable

# Automatically include all .c files recrusively in src folder
SRCS = $(shell find $(SRC_DIR) -name '*.c')
# Map source files to object files in build folder, preserving folder structure
OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS)) 

# Default target
all: $(TARGET)

# Link object files to create executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)



# Compile .c files into .o files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean compiled files
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all clean



