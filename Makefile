# EECS 348 Lab 8 Makefile
# Compiles both C programs for the lab assignment

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
TARGET1 = score
TARGET2 = tempconvo
SOURCE1 = score.c
SOURCE2 = tempconvo.c

# Default target - compile both programs
all: $(TARGET1) $(TARGET2)

# Compile the football score program
$(TARGET1): $(SOURCE1)
	$(CC) $(CFLAGS) -o $(TARGET1) $(SOURCE1)

# Compile the temperature conversion program
$(TARGET2): $(SOURCE2)
	$(CC) $(CFLAGS) -o $(TARGET2) $(SOURCE2)

# Clean up compiled files
clean:
	rm -f $(TARGET1) $(TARGET2)

# Run the football score program
run-score: $(TARGET1)
	./$(TARGET1)

# Run the temperature conversion program
run-temp: $(TARGET2)
	./$(TARGET2)

# Help target
help:
	@echo "Available targets:"
	@echo "  all        - Compile both programs (default)"
	@echo "  score      - Compile only the football score program"
	@echo "  tempconvo  - Compile only the temperature conversion program"
	@echo "  clean      - Remove compiled executables"
	@echo "  run-score  - Compile and run the football score program"
	@echo "  run-temp   - Compile and run the temperature conversion program"
	@echo "  help       - Show this help message"

.PHONY: all clean run-score run-temp help
