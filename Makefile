CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -pedantic
TEST_CFLAGS = $(CFLAGS) -Werror

SRC_DIR = src
TEST_DIR = tests
BUILD_DIR = build
BIN = kaizen

APP_SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/timer.c $(SRC_DIR)/cli_args.c
APP_OBJECTS = $(BUILD_DIR)/main.o $(BUILD_DIR)/timer.o $(BUILD_DIR)/cli_args.o

TIMER_TEST_BIN = $(BUILD_DIR)/timer_test
CLI_ARGS_TEST_BIN = $(BUILD_DIR)/cli_args_test
TEST_BINS = $(TIMER_TEST_BIN) $(CLI_ARGS_TEST_BIN)

all: $(BIN)

$(BIN): $(APP_OBJECTS)
	$(CC) $(APP_OBJECTS) -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/main.o: $(SRC_DIR)/main.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(SRC_DIR) -c $< -o $@

$(BUILD_DIR)/timer.o: $(SRC_DIR)/timer.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(SRC_DIR) -c $< -o $@

$(BUILD_DIR)/cli_args.o: $(SRC_DIR)/cli_args.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(SRC_DIR) -c $< -o $@

$(BUILD_DIR)/timer_test.o: $(TEST_DIR)/timer_test.c | $(BUILD_DIR)
	$(CC) $(TEST_CFLAGS) -I$(SRC_DIR) -c $< -o $@

$(BUILD_DIR)/cli_args_test.o: $(TEST_DIR)/cli_args_test.c | $(BUILD_DIR)
	$(CC) $(TEST_CFLAGS) -I$(SRC_DIR) -c $< -o $@

$(TIMER_TEST_BIN): $(BUILD_DIR)/timer_test.o $(BUILD_DIR)/timer.o
	$(CC) $(TEST_CFLAGS) $^ -o $@

$(CLI_ARGS_TEST_BIN): $(BUILD_DIR)/cli_args_test.o $(BUILD_DIR)/cli_args.o $(BUILD_DIR)/timer.o
	$(CC) $(TEST_CFLAGS) $^ -o $@

test: $(TEST_BINS)
	./$(TIMER_TEST_BIN)
	./$(CLI_ARGS_TEST_BIN)

clean:
	rm -rf $(BUILD_DIR) $(BIN)

.PHONY: all test clean
