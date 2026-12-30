#define _POSIX_C_SOURCE 200809L
#include "config.h"
#include "gpio.h"
#include "irled.h"
#include "waveform.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static uint64_t now_ns(void) {
    struct timespec now;
    if (clock_gettime(CLOCK_MONOTONIC, &now) < 0) return 0;
    return (uint64_t)now.tv_sec * 1000000000u + (uint64_t)now.tv_nsec;
}

static void sleep_us(uint32_t duration_us) {
    struct timespec delay = {(time_t)(duration_us / 1000000u), (long)(duration_us % 1000000u) * 1000L};
    while (nanosleep(&delay, &delay) < 0 && errno == EINTR) { }
}

static int leds_open(gpio_output_t *leds) {
    if (gpio_output_open(leds, IRLED_GPIO_CHIP, IRLED_RED_GPIO, IRLED_GREEN_GPIO) < 0) {
        perror("GPIO outputs"); return -1;
    }
    return 0;
}

/* Show a one-second green activity flash for each burst from the receiver. */
static int monitor_receiver(void) {
    gpio_output_t leds = {.fd = -1}; gpio_input_t receiver = {.fd = -1};
    if (leds_open(&leds) < 0) return 1;
    if (gpio_input_open(&receiver, IRLED_GPIO_CHIP, IRLED_IR_GPIO) < 0) {
        perror("IR receiver"); gpio_output_close(&leds); return 1;
    }
    puts("Waiting for IR remote activity; press Ctrl+C to stop.");
    uint64_t green_until = 0;
    for (;;) {
        edge_t edge;
        int ready = gpio_input_wait(&receiver, &edge, 50);
        if (ready < 0) { perror("receiver edge"); break; }
        uint64_t current = now_ns();
        if (ready > 0 && current >= green_until) {
            gpio_output_write(&leds, (led_state_t){false, true});
            green_until = current + 1000000000u;
            puts("IR activity detected");
        }
        if (green_until && now_ns() >= green_until) {
            gpio_output_write(&leds, (led_state_t){false, false}); green_until = 0;
        }
    }
    gpio_input_close(&receiver); gpio_output_close(&leds); return 1;
}

/* Record demodulated mark/space durations; the receiver has already removed the carrier. */
static int capture_signal(unsigned seconds, const char *path) {
    gpio_input_t receiver = {.fd = -1};
    if (gpio_input_open(&receiver, IRLED_GPIO_CHIP, IRLED_IR_GPIO) < 0) { perror("IR receiver"); return 1; }
    FILE *file = fopen(path, "w");
    if (!file) { perror(path); gpio_input_close(&receiver); return 1; }
    printf("Press and hold a remote button; capturing for %u seconds.\n", seconds);
    uint64_t deadline = now_ns() + (uint64_t)seconds * 1000000000u;
    edge_t previous = {0}; bool have_previous = false; int result = 0;
    while (now_ns() < deadline) {
        edge_t edge;
        int ready = gpio_input_wait(&receiver, &edge, 50);
        if (ready < 0) { perror("receiver edge"); result = 1; break; }
        if (ready == 0) continue;
        if (have_previous && edge.timestamp_ns > previous.timestamp_ns) {
            uint64_t duration = (edge.timestamp_ns - previous.timestamp_ns) / 1000u;
            if (duration && duration <= 1000000u && fprintf(file, "%c %llu\n", previous.active ? 'M' : 'S', (unsigned long long)duration) < 0) {
                perror("capture write"); result = 1; break;
            }
        }
        previous = edge; have_previous = true;
    }
    if (fclose(file) != 0) { perror("capture close"); result = 1; }
    gpio_input_close(&receiver);
    if (!result) printf("Saved receiver envelope to %s\n", path);
    return result;
}

/* Replay the saved envelope on red; the visible LED cannot reproduce the IR carrier. */
static int replay_signal(const char *path) {
    gpio_output_t leds = {.fd = -1}; FILE *file = fopen(path, "r");
    if (!file) { perror(path); return 1; }
    if (leds_open(&leds) < 0) { fclose(file); return 1; }
    waveform_segment_t segment; int read_result; size_t count = 0; int result = 0;
    while ((read_result = waveform_read(file, &segment)) > 0) {
        gpio_output_write(&leds, (led_state_t){segment.mark, false});
        sleep_us(segment.duration_us); ++count;
    }
    if (read_result < 0) { fprintf(stderr, "Invalid capture format in %s\n", path); result = 1; }
    if (!count && !result) { fprintf(stderr, "Capture file is empty: %s\n", path); result = 1; }
    gpio_output_write(&leds, (led_state_t){false, false});
    gpio_output_close(&leds); fclose(file);
    if (!result) printf("Replayed %zu receiver segments on the red LED.\n", count);
    return result;
}

static int print_state(void *unused, led_state_t state) {
    (void)unused; printf("red=%d green=%d\n", state.red, state.green); return 0;
}

int main(int argc, char **argv) {
    if (argc == 2 && !strcmp(argv[1], "monitor")) return monitor_receiver();
    if (argc == 4 && !strcmp(argv[1], "capture")) {
        char *end = NULL; unsigned long seconds = strtoul(argv[2], &end, 10);
        if (!end || *end || seconds == 0 || seconds > 3600) { fprintf(stderr, "capture seconds must be 1..3600\n"); return 2; }
        return capture_signal((unsigned)seconds, argv[3]);
    }
    if (argc == 3 && !strcmp(argv[1], "replay")) return replay_signal(argv[2]);
    if (argc < 3 || strcmp(argv[1], "simulate")) {
        fprintf(stderr, "usage: irled monitor | capture SECONDS FILE | replay FILE | simulate ACTION...\n"); return 2;
    }
    controller_t controller = {.context = NULL, .write = print_state, .state = {false, false}};
    for (int i = 2; i < argc; ++i) {
        action_t action;
        if (action_parse(argv[i], &action) < 0 || controller_apply(&controller, action) < 0) {
            fprintf(stderr, "invalid action: %s\n", argv[i]); return 1;
        }
        print_state(NULL, controller.state);
    }
    return 0;
}
