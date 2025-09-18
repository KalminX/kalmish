CC = gcc
CFLAGS = -Wall -g -Iinclude
LDFLAGS = -lcriterion

SRC = src/main.c src/shell.c src/builtins.c src/operators.c
OBJ = $(SRC:.c=.o)

TARGET = kalmish

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

tests: $(TARGET)
	# Unit tests
	$(CC) $(CFLAGS) -o tests/test_parser tests/test_parser.c src/shell.c src/operators.c src/builtins.c -lcriterion
	$(CC) $(CFLAGS) -o tests/test_builtins tests/test_builtins.c src/builtins.c src/shell.c src/operators.c -lcriterion
	$(CC) $(CFLAGS) -o tests/test_executor tests/test_executor.c src/operators.c src/shell.c src/builtins.c -lcriterion

	./tests/test_parser
	./tests/test_builtins
	./tests/test_executor

	# Integration tests
	bash tests/integration.sh

clean:
	rm -f $(OBJ) $(TARGET) tests/test_parser tests/test_builtins tests/test_executor
