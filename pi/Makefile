CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude
LDLIBS = -lgpiod

BUILD = build

TARGET = $(BUILD)/pi
SRCS = $(wildcard src/*.c)
OBJS = $(SRCS:src/%.c=$(BUILD)/%.o)

TEST_SRCS = $(wildcard tests/test_*.c)
TEST_BINS = $(TEST_SRCS:tests/%.c=$(BUILD)/%)

all: $(TARGET)

$(TARGET): $(OBJS) | $(BUILD)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDLIBS)

$(BUILD)/%.o: src/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/test_%: tests/test_%.c | $(BUILD)
	$(CC) $(CFLAGS) -o $@ $<

$(BUILD):
	mkdir -p $(BUILD)

run: $(TARGET)
	./$(TARGET)

test: $(TEST_BINS)
	@for t in $(TEST_BINS); do ./$$t || exit 1; done

# Stage untracked files under pi/ (respects .gitignore)
add:
	git ls-files -z --others --exclude-standard . | xargs -0 -r git add --
	git status --short .

clean:
	rm -rf $(BUILD)

.PHONY: all run test add clean
