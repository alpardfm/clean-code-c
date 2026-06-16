CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I src
SRC = src/main.c src/config.c src/domain.c src/repository.c src/service.c src/handler.c src/server.c src/shared.c
TEST_SRC = test/test_service.c src/config.c src/domain.c src/repository.c src/service.c src/shared.c
BIN = bin/server
TEST_BIN = bin/test

.PHONY: run build test clean

# Build the server
build:
	@mkdir -p bin
	$(CC) $(CFLAGS) -o $(BIN) $(SRC)

# Run the server
run: build
	./$(BIN)

# Build and run tests
test:
	@mkdir -p bin
	$(CC) $(CFLAGS) -o $(TEST_BIN) $(TEST_SRC)
	./$(TEST_BIN)

# Clean build artifacts
clean:
	rm -rf bin/
