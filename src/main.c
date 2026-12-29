#define _POSIX_C_SOURCE 200809L
#include "config.h"
#include "gpio.h"
#include "irled.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

static int print_state(void *unused, led_state_t state) {
    (void)unused;
    printf("red=%d green=%d\n", state.red, state.green);
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 3 || (strcmp(argv[1], "simulate") && strcmp(argv[1], "gpio"))) {
        fprintf(stderr, "usage: irled simulate|gpio ACTION...\n");
        return 2;
    }

    gpio_output_t hardware = {.fd = -1};
    bool physical = !strcmp(argv[1], "gpio");
    if (physical && gpio_output_open(&hardware, IRLED_GPIO_CHIP,
                                      IRLED_RED_GPIO, IRLED_GREEN_GPIO) < 0) {
        perror("GPIO request");
        return 1;
    }

    controller_t controller = {
        .context = physical ? (void *)&hardware : NULL,
        .write = physical ? gpio_output_write : print_state,
        .state = {false, false}
    };

    int result = 0;
    for (int i = 2; i < argc; ++i) {
        action_t action;
        if (action_parse(argv[i], &action) < 0 ||
            controller_apply(&controller, action) < 0) {
            fprintf(stderr, "invalid action or GPIO write failed: %s\n", argv[i]);
            result = 1;
            break;
        }
        if (physical) {
            struct timespec delay = {1, 0};
            nanosleep(&delay, NULL);
        } else {
            print_state(NULL, controller.state);
        }
    }

    if (physical) gpio_output_close(&hardware);
    return result;
}
