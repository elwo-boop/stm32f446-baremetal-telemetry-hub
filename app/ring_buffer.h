#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stdbool.h>

/* A capacity that is 2^k allows wrapping around the end of the buffer using
 * just a single bitwise AND instruction instead of slower modulo operations. */

struct ring_buffer {
    uint8_t *buf;
    uint32_t mask;
    volatile uint32_t head;
    volatile uint32_t tail;
};

bool rb_init(struct ring_buffer *rb, uint8_t *addr, uint32_t capacity);
bool rb_push(struct ring_buffer *rb, uint8_t byte);
bool rb_pop(struct ring_buffer *rb, uint8_t *out);
uint32_t rb_count(const struct ring_buffer *rb);

#endif
