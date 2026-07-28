CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
SANITIZER_FLAGS = -fsanitize=address,undefined -fno-omit-frame-pointer -g

SOURCES := $(wildcard code/*.c)
PROGRAMS := $(patsubst code/%.c,build/bin/%,$(SOURCES))
TEST_SOURCES := $(wildcard tests/test_*.c)
TEST_PROGRAMS := $(patsubst tests/%.c,build/tests/%,$(TEST_SOURCES))

.PHONY: all build test smoke outputs sanitize links clean

all: test

build: $(PROGRAMS)

build/bin/%: code/%.c
	@mkdir -p build/bin
	$(CC) $(CFLAGS) $< -o $@

build/tests/%: tests/%.c
	@mkdir -p build/tests
	$(CC) $(CFLAGS) $< -o $@

smoke: build
	@for program in $(PROGRAMS); do \
		echo "[RUN] $$program"; \
		"$$program" >/dev/null || exit 1; \
	done

outputs: build
	@ruby tests/check_outputs.rb

test: $(TEST_PROGRAMS) smoke outputs links
	@for test_program in $(TEST_PROGRAMS); do \
		echo "[TEST] $$test_program"; \
		"$$test_program" || exit 1; \
	done
	@echo "All tests passed."

sanitize:
	@mkdir -p build/sanitize
	@for source in $(SOURCES); do \
		name=$$(basename "$$source" .c); \
		echo "[SANITIZE] $$source"; \
		$(CC) $(CFLAGS) $(SANITIZER_FLAGS) "$$source" \
			-o "build/sanitize/$$name" || exit 1; \
		ASAN_OPTIONS=detect_leaks=0 "build/sanitize/$$name" >/dev/null || exit 1; \
	done

links:
	@LC_ALL=en_US.UTF-8 ruby -E UTF-8:UTF-8 tests/check_links.rb

clean:
	rm -rf build
