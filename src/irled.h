#ifndef IRLED_H
#define IRLED_H
#include <stdbool.h>
#include <stdint.h>
typedef enum { ACT_RED, ACT_GREEN, ACT_OFF, ACT_TOGGLE } action_t;
typedef struct { bool red, green; } led_state_t;
typedef struct { uint64_t timestamp_ns; bool active; } edge_t;
typedef int (*write_state_fn)(void *, led_state_t);
typedef struct { void *context; write_state_fn write; led_state_t state; } controller_t;
/* Convert a CLI word into a supported indicator action. */
int action_parse(const char *, action_t *);
/* Apply an action and commit state only after a successful hardware write. */
int controller_apply(controller_t *, action_t);
/* Select the idle or receiver-confirmed LED indication. */
led_state_t irled_confirmation_state(bool edge_seen);
#endif
