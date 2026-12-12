CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Werror -pedantic -g -Iinclude
DEPFLAGS := -MMD -MP
LDFLAGS :=

BUILD_DIR := build
TARGET := $(BUILD_DIR)/blackjack
TEST_TARGET := $(BUILD_DIR)/test_runner

SRCS := $(wildcard src/*.c)
CORE_SRCS := $(filter-out src/main.c,$(SRCS))
OBJS := $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(SRCS))
CORE_OBJS := $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(CORE_SRCS))
DEPS := $(OBJS:.o=.d)

TEST_SRCS := $(wildcard tests/*.c)
CHECK_CFLAGS := $(shell pkg-config --cflags check 2>/dev/null)
CHECK_LIBS := $(shell pkg-config --libs check 2>/dev/null || echo "-lcheck -lm -lpthread -lrt")

VALGRIND_FLAGS := --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1

.PHONY: all run test sanitize valgrind docs compile_commands clean

all: $(TARGET)

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@ $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

$(TEST_TARGET): $(CORE_OBJS) $(TEST_SRCS) | $(BUILD_DIR)
	@if [ -z "$(TEST_SRCS)" ]; then \
		echo "Nenhum arquivo de teste encontrado em tests/."; \
		exit 1; \
	fi
	$(CC) $(CFLAGS) $(CHECK_CFLAGS) $(CORE_OBJS) $(TEST_SRCS) -o $@ $(CHECK_LIBS)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

sanitize: | $(BUILD_DIR)
	@if [ -z "$(TEST_SRCS)" ]; then \
		echo "Nenhum arquivo de teste encontrado em tests/."; \
		exit 1; \
	fi
	$(CC) $(CFLAGS) -fsanitize=address,undefined $(CHECK_CFLAGS) $(CORE_SRCS) $(TEST_SRCS) -o $(BUILD_DIR)/test_asan $(CHECK_LIBS)
	CK_FORK=no ./$(BUILD_DIR)/test_asan

valgrind:
	@if [ -n "$(TEST_SRCS)" ]; then \
		$(MAKE) $(TEST_TARGET) && CK_FORK=no valgrind $(VALGRIND_FLAGS) ./$(TEST_TARGET); \
	else \
		$(MAKE) $(TARGET) && valgrind $(VALGRIND_FLAGS) ./$(TARGET); \
	fi

docs:
	doxygen docs/Doxyfile

compile_commands:
	@printf '[\n' > compile_commands.json
	@first=1; \
	for src in $(SRCS) $(TEST_SRCS); do \
		[ -f "$$src" ] || continue; \
		if [ $$first -eq 0 ]; then printf ',\n' >> compile_commands.json; fi; \
		first=0; \
		extra=""; \
		case "$$src" in tests/*) extra=" $(CHECK_CFLAGS)";; esac; \
		printf '  {\n    "directory": "%s",\n    "command": "%s %s%s -c %s",\n    "file": "%s"\n  }' \
			"$(CURDIR)" "$(CC)" "$(CFLAGS)" "$$extra" "$$src" "$$src" >> compile_commands.json; \
	done
	@printf '\n]\n' >> compile_commands.json
	@echo "Generated compile_commands.json"

clean:
	rm -rf $(BUILD_DIR) docs/html docs/latex

-include $(DEPS)
