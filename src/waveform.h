#ifndef IRLED_WAVEFORM_H
#define IRLED_WAVEFORM_H
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
typedef struct { bool mark; uint32_t duration_us; } waveform_segment_t;
/* Read one validated mark/space segment; return 1, EOF as 0, or malformed as -1. */
int waveform_read(FILE *, waveform_segment_t *);
#endif
