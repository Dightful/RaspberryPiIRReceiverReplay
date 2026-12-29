#ifndef IRLED_H
#define IRLED_H
#include <stdbool.h>
typedef enum { ACT_RED, ACT_GREEN, ACT_OFF, ACT_TOGGLE } action_t;
typedef struct { bool red, green; } led_state_t;
typedef int (*write_state_fn)(void *, led_state_t);
typedef struct { void *context; write_state_fn write; led_state_t state; } controller_t;
int action_parse(const char *, action_t *);
int controller_apply(controller_t *, action_t);
#endif
