#ifndef IRLED_LIRC_TX_H
#define IRLED_LIRC_TX_H
#include <stddef.h>
#include <stdint.h>
typedef struct { int fd; } lirc_tx_t;
/* Open the LIRC device and configure pulse mode and the carrier frequency. */
int lirc_tx_open(lirc_tx_t *, const char *, unsigned);
/* Send alternating mark/space durations, in microseconds, to the driver. */
int lirc_tx_send(lirc_tx_t *, const uint32_t *, size_t);
int lirc_tx_send_file(lirc_tx_t *, const char *);
void lirc_tx_close(lirc_tx_t *);
/* Build the sample Sony SIRC 12-bit power waveform without accessing hardware. */
int lirc_tx_build_sony_power(uint32_t *, size_t, size_t *);
int lirc_tx_sony_tv_power(lirc_tx_t *);
#endif
