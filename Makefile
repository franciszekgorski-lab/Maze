# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -Wextra -O2 `sdl2-config --cflags`

# Linker flags
LDFLAGS = `sdl2-config --libs`

# Output program name
TARGET = maze

# Source files
SRC = 343326.c stack.c cell.c maze.c utils.c graph.c

# Object files (replace .c with .o)
OBJ = $(SRC:.c=.o)

# Default rule
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET) $(LDFLAGS)

# Build object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Cleanup
clean:
	rm -f $(OBJ)

