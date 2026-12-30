#define _DEFAULT_SOURCE
#include "gpio.h"
#include <fcntl.h>
#include <linux/gpio.h>
#include <poll.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>
/* Request both LED lines together and initialize them off. */
int gpio_output_open(gpio_output_t *g, const char *chip, unsigned red, unsigned green) {
    struct gpiohandle_request request = {0};
    int fd = open(chip, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return -1;
    request.lineoffsets[0] = red;
    request.lineoffsets[1] = green;
    request.lines = 2;
    request.flags = GPIOHANDLE_REQUEST_OUTPUT;
    snprintf(request.consumer_label, sizeof(request.consumer_label), "irled-c");
    int rc = ioctl(fd, GPIO_GET_LINEHANDLE_IOCTL, &request); close(fd);
    if (rc < 0) return -1;
    g->fd = request.fd;
    struct gpiohandle_data initial = {0};
    if (ioctl(g->fd, GPIOHANDLE_SET_LINE_VALUES_IOCTL, &initial) < 0) {
        close(g->fd); g->fd = -1; return -1;
    }
    return 0;
}
/* Apply red and green output levels together. */
int gpio_output_write(void *context, led_state_t state) {
    gpio_output_t *g = context;
    struct gpiohandle_data data = {0};
    data.values[0] = state.red;
    data.values[1] = state.green;
    return ioctl(g->fd, GPIOHANDLE_SET_LINE_VALUES_IOCTL, &data);
}
/* Leave both indicators off before releasing the GPIO handle. */
void gpio_output_close(gpio_output_t *g) {
    if (g->fd >= 0) { gpio_output_write(g, (led_state_t){false, false}); close(g->fd); g->fd = -1; }
}
/* Request both edge directions so demodulated receiver activity is observable. */
int gpio_input_open(gpio_input_t *g, const char *chip, unsigned pin) {
    struct gpioevent_request request = {0};
    int fd = open(chip, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return -1;
    request.lineoffset = pin;
    request.handleflags = GPIOHANDLE_REQUEST_INPUT;
    request.eventflags = GPIOEVENT_REQUEST_BOTH_EDGES;
    snprintf(request.consumer_label, sizeof(request.consumer_label), "irled-ir");
    int rc = ioctl(fd, GPIO_GET_LINEEVENT_IOCTL, &request); close(fd);
    if (rc < 0) return -1;
    g->fd = request.fd; return 0;
}
/* Poll for a receiver edge and consume the kernel event if present. */
int gpio_input_wait(gpio_input_t *g, edge_t *edge, int timeout_ms) {
    struct pollfd descriptor = {.fd = g->fd, .events = POLLIN};
    int ready = poll(&descriptor, 1, timeout_ms);
    if (ready <= 0) return ready;
    struct gpioevent_data event;
    if (read(g->fd, &event, sizeof(event)) != (ssize_t)sizeof(event)) return -1;
    edge->timestamp_ns = event.timestamp;
    edge->active = event.id == GPIOEVENT_EVENT_FALLING_EDGE;
    return 1;
}
/* Release the receiver event handle. */
void gpio_input_close(gpio_input_t *g) { if (g->fd >= 0) close(g->fd); g->fd = -1; }
