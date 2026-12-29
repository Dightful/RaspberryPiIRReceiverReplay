#include "lirc_tx.h"
#include <assert.h>
#include <stdio.h>
/* Verify the fixed Sony frame shape without opening the hardware device. */
int main(void) {
    uint32_t pulse[26];
    size_t count = 0;
    assert(lirc_tx_build_sony_power(pulse, 26, &count) == 0);
    assert(count == 26);
    assert(pulse[0] == 2400 && pulse[1] == 600);
    assert(pulse[2] == 1200 && pulse[3] == 600);
    assert(pulse[25] == 600);
    assert(lirc_tx_build_sony_power(pulse, 25, &count) < 0);
    puts("IR waveform tests passed");
    return 0;
}
