#ifndef IRLED_GPIO_H
#define IRLED_GPIO_H
#include "irled.h"
typedef struct { int fd; } gpio_output_t;
typedef struct { int fd; } gpio_input_t;
/* Claim both LED output lines and initialize them low. */
int gpio_output_open(gpio_output_t *, const char *, unsigned, unsigned);
/* Apply both indicator states in a single GPIO request. */
int gpio_output_write(void *, led_state_t);
/* Turn indicators off and release their line handle. */
void gpio_output_close(gpio_output_t *);
/* Claim an input line and request rising and falling edge events. */
int gpio_input_open(gpio_input_t *, const char *, unsigned);
/* Return timestamp and active-low state for a receiver edge. */
int gpio_input_wait(gpio_input_t *, edge_t *, int timeout_ms);
void gpio_input_close(gpio_input_t *);
#endif
