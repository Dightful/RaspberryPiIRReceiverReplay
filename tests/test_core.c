#include "irled.h"
#include <assert.h>
#include <stdio.h>
/* Hardware callback mock keeps the controller test independent of a Pi. */
typedef struct { led_state_t state; int writes; int fail; } mock_t;
static int write_mock(void *context, led_state_t state) {
    mock_t *mock = context; ++mock->writes;
    if (mock->fail) return -1;
    mock->state = state; return 0;
}
/* Cover action parsing, state changes, write failure, and receiver indication. */
int main(void) {
    mock_t mock = {{false, false}, 0, 0};
    controller_t c = {&mock, write_mock, {false, false}};
    action_t action;
    assert(action_parse("red", &action) == 0 && action == ACT_RED);
    assert(action_parse("green", &action) == 0 && action == ACT_GREEN);
    assert(action_parse("off", &action) == 0 && action == ACT_OFF);
    assert(action_parse("toggle", &action) == 0 && action == ACT_TOGGLE);
    assert(action_parse("unknown", &action) < 0);
    assert(controller_apply(&c, ACT_RED) == 0 && mock.state.red && !mock.state.green);
    assert(controller_apply(&c, ACT_GREEN) == 0 && !mock.state.red && mock.state.green);
    assert(controller_apply(&c, ACT_TOGGLE) == 0 && mock.state.red && !mock.state.green);
    assert(controller_apply(&c, ACT_OFF) == 0 && !mock.state.red && !mock.state.green);
    mock.fail = 1;
    assert(controller_apply(&c, ACT_RED) < 0);
    assert(!c.state.red && !c.state.green);
    assert(mock.writes == 5);
    assert(!irled_confirmation_state(false).green);
    assert(irled_confirmation_state(true).green);
    puts("LED and receiver state tests passed");
    return 0;
}
