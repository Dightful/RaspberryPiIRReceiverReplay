#define _DEFAULT_SOURCE
#include "gpio.h"
#include <fcntl.h>
#include <linux/gpio.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>
int gpio_output_open(gpio_output_t *g, const char *chip, unsigned red, unsigned green) {
    struct gpiohandle_request request = {0};
    int fd = open(chip, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return -1;
    request.lineoffsets[0] = red;
    request.lineoffsets[1] = green;
    request.lines = 2;
    request.flags = GPIOHANDLE_REQUEST_OUTPUT;
    snprintf(request.consumer_label, sizeof(request.consumer_label), "irled-c");
    int rc = ioctl(fd, GPIO_GET_LINEHANDLE_IOCTL, &request);
    close(fd);
    if (rc < 0) return -1;
    g->fd = request.fd;
    struct gpiohandle_data initial = {0};
    if (ioctl(g->fd, GPIOHANDLE_SET_LINE_VALUES_IOCTL, &initial) < 0) {
        close(g->fd);
        g->fd = -1;
        return -1;
    }
    return 0;
}
int gpio_output_write(void *context, led_state_t state) {
    gpio_output_t *g = context;
    struct gpiohandle_data data = {0};
    data.values[0] = state.red;
    data.values[1] = state.green;
    return ioctl(g->fd, GPIOHANDLE_SET_LINE_VALUES_IOCTL, &data);
}
void gpio_output_close(gpio_output_t *g) {
    if (g->fd >= 0) {
        gpio_output_write(g, (led_state_t){false, false});
        close(g->fd);
        g->fd = -1;
    }
}
