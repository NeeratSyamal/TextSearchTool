# Compiler and flags
CC = gcc
CFLAGS = -Wall -g
SRC = main.c player.c snake.c undo.c
OBJ = $(SRC:.c=.o)
TARGET = game

# Build the game in regular mode
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

# DARK mode compilation (adds -DDARK to define the DARK feature)
dark: CFLAGS += -DDARK
dark: clean $(TARGET)

# Rule to compile object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up compiled files
clean:
	rm -f $(OBJ) $(TARGET)

# Phony targets
.PHONY: all dark clean
