# ===== Compiler =====
CC      := gcc

# ===== Compiler Flags =====
CFLAGS  := -Wall -Wextra -Werror -g

# ===== Target Executable =====
TARGET  := calc

# ===== Source Files =====
SRC     := main.c operation.c

# ===== Object Files =====
OBJ     := $(SRC:.c=.o)

# ===== PHONY Targets =====
.PHONY: all clean rebuild

# ===== Default target =====
all: $(TARGET)

# ===== Link object files to create executable =====
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# ===== Compile .c files into .o files =====
%.o: %.c header.h
	$(CC) $(CFLAGS) -c $< -o $@

# ===== Remove generated files =====
clean:
	rm -f $(OBJ) $(TARGET)

# ===== Clean and rebuild everything =====
rebuild: clean all
