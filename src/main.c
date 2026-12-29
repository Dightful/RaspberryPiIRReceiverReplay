#define _POSIX_C_SOURCE 200809L
#include "config.h"
#include "gpio.h"
#include "irled.h"
#include "lirc_tx.h"
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

typedef struct { lirc_tx_t *tx; const uint32_t *durations; size_t count; int result; } tx_job_t;
typedef struct { gpio_input_t *input; atomic_bool stop, seen; } rx_job_t;
/* Let the kernel LIRC driver emit the timed waveform. */
static void *send_worker(void *context) {
    tx_job_t *job = context; job->result = lirc_tx_send(job->tx, job->durations, job->count); return NULL;
}
/* Watch receiver events during transmit, so short pulses are not missed afterward. */
static void *receive_worker(void *context) {
    rx_job_t *job = context;
    while (!atomic_load(&job->stop)) {
        int seen = gpio_input_wait(job->input, 20);
        if (seen > 0) atomic_store(&job->seen, true);
        else if (seen < 0) break;
    }
    return NULL;
}
static int print_state(void *unused, led_state_t state) {
    (void)unused; printf("red=%d green=%d\n", state.red, state.green); return 0;
}
/* Drive red for each IR mark while a receiver thread watches the optical input. */
static int send_with_indicators(lirc_tx_t *tx, gpio_output_t *led, gpio_input_t *input,
                                const uint32_t *durations, size_t count, bool *edge_seen) {
    tx_job_t tx_job = {tx, durations, count, -1};
    rx_job_t rx_job = {.input = input, .stop = ATOMIC_VAR_INIT(false), .seen = ATOMIC_VAR_INIT(false)};
    pthread_t transmitter, receiver;
    if (pthread_create(&receiver, NULL, receive_worker, &rx_job) != 0) return -1;
    if (pthread_create(&transmitter, NULL, send_worker, &tx_job) != 0) {
        atomic_store(&rx_job.stop, true); pthread_join(receiver, NULL); return -1;
    }
    for (size_t i = 0; i < count; ++i) {
        gpio_output_write(led, (led_state_t){(i % 2) == 0, false});
        struct timespec delay = {(time_t)(durations[i] / 1000000u), (long)(durations[i] % 1000000u) * 1000L};
        while (nanosleep(&delay, &delay) < 0) { }
    }
    pthread_join(transmitter, NULL);
    atomic_store(&rx_job.stop, true); pthread_join(receiver, NULL);
    *edge_seen = atomic_load(&rx_job.seen);
    gpio_output_write(led, irled_confirmation_state(*edge_seen));
    if (*edge_seen) { struct timespec flash = {0, 150000000}; nanosleep(&flash, NULL); }
    gpio_output_write(led, irled_confirmation_state(false));
    return tx_job.result;
}
static int run_sony_power(void) {
    lirc_tx_t tx = {.fd = -1}; gpio_output_t leds = {.fd = -1}; gpio_input_t input = {.fd = -1};
    uint32_t pulse[26]; size_t count; bool detected = false;
    if (gpio_output_open(&leds, IRLED_GPIO_CHIP, IRLED_RED_GPIO, IRLED_GREEN_GPIO) < 0) { perror("GPIO output"); return 1; }
    if (gpio_input_open(&input, IRLED_GPIO_CHIP, IRLED_IR_GPIO) < 0) { perror("IR receiver"); gpio_output_close(&leds); return 1; }
    if (lirc_tx_open(&tx, IRLED_LIRC_DEVICE, 40000) < 0) { perror("LIRC transmitter"); gpio_input_close(&input); gpio_output_close(&leds); return 1; }
    int rc = lirc_tx_build_sony_power(pulse, 26, &count);
    if (rc == 0) rc = send_with_indicators(&tx, &leds, &input, pulse, count, &detected);
    lirc_tx_close(&tx); gpio_input_close(&input); gpio_output_close(&leds);
    puts(detected ? "Receiver detected IR activity." : "No receiver edge detected.");
    return rc < 0 ? 1 : 0;
}
int main(int argc, char **argv) {
    if (argc == 2 && (!strcmp(argv[1], "sony-power") || !strcmp(argv[1], "send-confirm"))) return run_sony_power();
    if (argc < 3 || (strcmp(argv[1], "simulate") && strcmp(argv[1], "gpio"))) {
        fprintf(stderr, "usage: irled simulate|gpio ACTION... | sony-power\n"); return 2;
    }
    gpio_output_t hardware = {.fd = -1}; bool physical = !strcmp(argv[1], "gpio");
    if (physical && gpio_output_open(&hardware, IRLED_GPIO_CHIP, IRLED_RED_GPIO, IRLED_GREEN_GPIO) < 0) { perror("GPIO request"); return 1; }
    controller_t controller = {.context = physical ? (void *)&hardware : NULL,
        .write = physical ? gpio_output_write : print_state, .state = {false, false}};
    int result = 0;
    for (int i = 2; i < argc; ++i) {
        action_t action;
        if (action_parse(argv[i], &action) < 0 || controller_apply(&controller, action) < 0) {
            fprintf(stderr, "invalid action or GPIO write failed: %s\n", argv[i]); result = 1; break;
        }
        if (physical) { struct timespec delay = {1, 0}; nanosleep(&delay, NULL); }
        else print_state(NULL, controller.state);
    }
    if (physical) gpio_output_close(&hardware);
    return result;
}
