CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2 -g
CPPFLAGS += -Iinclude
LDLIBS += -pthread
BUILD := build
SOURCES := $(wildcard src/*.c)
OBJECTS := $(patsubst src/%.c,$(BUILD)/%.o,$(SOURCES))
TARGET := $(BUILD)/document_analyzer
UNIT_TARGET := $(BUILD)/test_keyword_search
.PHONY: all clean test
all: $(TARGET)
$(BUILD):
	mkdir -p $@
$(BUILD)/%.o: src/%.c | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -pthread -c $< -o $@
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -pthread $^ $(LDLIBS) -o $@

$(UNIT_TARGET): tests/unit/test_keyword_search.c src/keyword_search.c | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -o $@
clean:
	rm -rf $(BUILD)
test: all $(UNIT_TARGET)
	./$(UNIT_TARGET)
	bash tests/run_tests.sh
