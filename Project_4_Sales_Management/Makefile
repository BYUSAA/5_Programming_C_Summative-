CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2 -g
CPPFLAGS += -Iinclude
BUILD := build
SOURCES := $(wildcard src/*.c)
OBJECTS := $(patsubst src/%.c,$(BUILD)/%.o,$(SOURCES))
TARGET := $(BUILD)/sales_manager
UNIT_TARGET := $(BUILD)/test_sales_core
.PHONY: all clean test
all: $(TARGET)
$(BUILD):
	mkdir -p $@
$(BUILD)/%.o: src/%.c | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@

$(UNIT_TARGET): tests/unit/test_sales_core.c src/transaction_manager.c src/validation.c src/input.c src/sales_operations.c src/callbacks.c | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -o $@
clean:
	rm -rf $(BUILD)
test: all $(UNIT_TARGET)
	./$(UNIT_TARGET)
	bash tests/run_tests.sh
