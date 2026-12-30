#include "waveform.h"

int waveform_read(FILE *file, waveform_segment_t *segment) {
    char kind;
    unsigned duration;
    int matched = fscanf(file, " %c %u", &kind, &duration);
    if (matched == EOF) return feof(file) ? 0 : -1;
    if (matched != 2 || (kind != 'M' && kind != 'S') || duration == 0 || duration > 1000000u) return -1;
    int trailing = fgetc(file);
    if (trailing != '\n' && trailing != EOF) {
        while (trailing != '\n' && trailing != EOF) trailing = fgetc(file);
        return -1;
    }
    segment->mark = kind == 'M';
    segment->duration_us = (uint32_t)duration;
    return 1;
}
