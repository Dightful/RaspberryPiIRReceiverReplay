CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic
CPPFLAGS += -Isrc
LDLIBS += -pthread
BUILD := build
.PHONY: all test check clean
all: $(BUILD)/irled
$(BUILD):
	mkdir -p $(BUILD)
$(BUILD)/irled: src/main.c src/irled.c src/gpio.c src/lirc_tx.c src/irled.h src/gpio.h src/lirc_tx.h src/config.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/main.c src/irled.c src/gpio.c src/lirc_tx.c $(LDLIBS) -o $@
$(BUILD)/test_core: tests/test_core.c src/irled.c src/irled.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_core.c src/irled.c -o $@
$(BUILD)/test_tx: tests/test_tx.c src/lirc_tx.c src/lirc_tx.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_tx.c src/lirc_tx.c -o $@
test: all $(BUILD)/test_core $(BUILD)/test_tx
	./$(BUILD)/test_core
	./$(BUILD)/test_tx
	./$(BUILD)/irled simulate red green off
check: all test
clean:
	rm -rf $(BUILD)
