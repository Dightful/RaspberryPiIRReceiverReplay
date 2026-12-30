CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic
CPPFLAGS += -Isrc
BUILD := build
.PHONY: all test check clean
all: $(BUILD)/irled
$(BUILD):
	mkdir -p $(BUILD)
$(BUILD)/irled: src/main.c src/irled.c src/gpio.c src/waveform.c src/irled.h src/gpio.h src/waveform.h src/config.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/main.c src/irled.c src/gpio.c src/waveform.c -o $@
$(BUILD)/test_core: tests/test_core.c src/irled.c src/irled.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_core.c src/irled.c -o $@
$(BUILD)/test_waveform: tests/test_waveform.c src/waveform.c src/waveform.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_waveform.c src/waveform.c -o $@
test: all $(BUILD)/test_core $(BUILD)/test_waveform
	./$(BUILD)/test_core
	./$(BUILD)/test_waveform
	./$(BUILD)/irled simulate red green off
check: all test
clean:
	rm -rf $(BUILD)
