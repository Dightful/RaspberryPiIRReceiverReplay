#ifndef IRLED_GPIO_H
#define IRLED_GPIO_H
#include "irled.h"
typedef struct { int fd; } gpio_output_t;
int gpio_output_open(gpio_output_t *, const char *, unsigned, unsigned);
int gpio_output_write(void *, led_state_t);
void gpio_output_close(gpio_output_t *);
#endif
