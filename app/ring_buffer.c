#include "ring_buffer.h"

#include <stdatomic.h>

bool rb_init(struct ring_buffer *rb, uint8_t *addr, uint32_t capacity)
{
    if (!rb || !addr || capacity < 2U)
        return false;

    if ((capacity & (capacity - 1U)) != 0)
        return false;

    rb->buf = addr;
    rb->mask = capacity - 1U;
    rb->head = 0U;
    rb->tail = 0U;

    return true;
}

bool rb_push(struct ring_buffer *rb, uint8_t byte)
{
    if (!rb)
        return false;

    uint32_t head = rb->head;
    uint32_t next_head = (head + 1U) & rb->mask;

    /* check for full buffer */
    if (next_head == rb->tail)
        return false; 

    rb->buf[head] = byte;
    atomic_thread_fence(memory_order_release);
    rb->head = next_head;

    return true;
}

bool rb_pop(struct ring_buffer *rb, uint8_t *out)
{
    if (!rb || !out)
        return false;

    uint32_t tail = rb->tail;

    /* check empty buffer */
    if (rb->head == tail)
        return false;

    *out = rb->buf[tail];
    atomic_thread_fence(memory_order_release);
    rb->tail = (tail + 1U) & rb->mask;

    return true;
}

uint32_t rb_count(const struct ring_buffer *rb)
{
    if (!rb)
        return 0U;

    return ((rb->head - rb->tail) & rb->mask);
}
