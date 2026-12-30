#include "waveform.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    FILE *file = tmpfile();
    assert(file);
    fputs("M 600\nS 1200\n", file);
    rewind(file);
    waveform_segment_t segment;
    assert(waveform_read(file, &segment) == 1 && segment.mark && segment.duration_us == 600);
    assert(waveform_read(file, &segment) == 1 && !segment.mark && segment.duration_us == 1200);
    assert(waveform_read(file, &segment) == 0);
    fclose(file);

    file = tmpfile();
    assert(file);
    fputs("X 200\n", file);
    rewind(file);
    assert(waveform_read(file, &segment) < 0);
    fclose(file);
    puts("Waveform capture tests passed");
    return 0;
}
