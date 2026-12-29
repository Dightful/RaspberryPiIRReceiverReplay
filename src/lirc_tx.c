#define _DEFAULT_SOURCE
#include "lirc_tx.h"
#include <fcntl.h>
#include <linux/lirc.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

/* Configure the kernel LIRC transmitter before any frame is sent. */
int lirc_tx_open(lirc_tx_t *tx, const char *device, unsigned carrier) {
    tx->fd = -1;
    int fd = open(device, O_RDWR | O_CLOEXEC);
    if (fd < 0) return -1;
    int mode = LIRC_MODE_PULSE;
    if (ioctl(fd, LIRC_SET_SEND_MODE, &mode) < 0 ||
        ioctl(fd, LIRC_SET_SEND_CARRIER, &carrier) < 0) {
        close(fd);
        return -1;
    }
    tx->fd = fd;
    return 0;
}

/* LIRC interprets each duration as an alternating carrier mark and space. */
int lirc_tx_send(lirc_tx_t *tx, const uint32_t *durations, size_t count) {
    if (tx->fd < 0 || !durations || !count) return -1;
    ssize_t bytes = write(tx->fd, durations, count * sizeof(*durations));
    return bytes == (ssize_t)(count * sizeof(*durations)) ? 0 : -1;
}

/* Read a bounded raw waveform file; reject malformed or empty input. */
int lirc_tx_send_file(lirc_tx_t *tx, const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return -1;
    uint32_t values[512];
    size_t n = 0;
    unsigned long value;
    while (fscanf(f, "%lu", &value) == 1 && n < 512 && value > 0 && value <= 1000000)
        values[n++] = (uint32_t)value;
    int bad = ferror(f) || !feof(f) || n < 2;
    fclose(f);
    return bad ? -1 : lirc_tx_send(tx, values, n);
}

/* Release the LIRC file descriptor when transmission is finished. */
void lirc_tx_close(lirc_tx_t *tx) {
    if (tx->fd >= 0) close(tx->fd);
    tx->fd = -1;
}

/* Create a 12-bit Sony SIRC example: TV device 1, power command 21. */
int lirc_tx_build_sony_power(uint32_t *pulse, size_t capacity, size_t *count) {
    if (!pulse || !count || capacity < 26) return -1;
    size_t n = 0;
    pulse[n++] = 2400;
    pulse[n++] = 600;
    const uint16_t frame = (uint16_t)((21u << 7) | 1u);
    for (unsigned bit = 0; bit < 12; ++bit) {
        pulse[n++] = (frame & (1u << bit)) ? 1200 : 600;
        pulse[n++] = 600;
    }
    *count = n;
    return 0;
}

int lirc_tx_sony_tv_power(lirc_tx_t *tx) {
    uint32_t pulse[26];
    size_t count;
    if (lirc_tx_build_sony_power(pulse, 26, &count) < 0) return -1;
    return lirc_tx_send(tx, pulse, count);
}
