#include "irled.h"
#include <string.h>
/* Convert the command-line word to a typed LED action. */
int action_parse(const char *s, action_t *a) {
    if (!strcmp(s, "red")) *a = ACT_RED;
    else if (!strcmp(s, "green")) *a = ACT_GREEN;
    else if (!strcmp(s, "off")) *a = ACT_OFF;
    else if (!strcmp(s, "toggle")) *a = ACT_TOGGLE;
    else return -1;
    return 0;
}
/* Update controller state only after its output callback succeeds. */
int controller_apply(controller_t *c, action_t a) {
    led_state_t next = c->state;
    switch (a) {
    case ACT_RED: next = (led_state_t){true, false}; break;
    case ACT_GREEN: next = (led_state_t){false, true}; break;
    case ACT_OFF: next = (led_state_t){false, false}; break;
    case ACT_TOGGLE: next = (led_state_t){!next.red, !next.green}; break;
    default: return -1;
    }
    if (c->write && c->write(c->context, next) < 0) return -1;
    c->state = next; return 0;
}
/* Green marks a receiver edge; both LEDs stay off when none was observed. */
led_state_t irled_confirmation_state(bool edge_seen) {
    return (led_state_t){false, edge_seen};
}
