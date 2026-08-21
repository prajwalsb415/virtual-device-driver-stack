#include "ring_buffer.h"

void RingBuffer_Init(RingBuffer_t *rb) {
    rb->head = 0;
    rb->tail = 0;
}

bool RingBuffer_Push(RingBuffer_t *rb, uint8_t byte) {
    uint8_t next_head = (rb->head + 1) & (RING_BUFFER_SIZE - 1);
    if (next_head == rb->tail) return false;
    rb->buffer[rb->head] = byte;
    rb->head = next_head;
    return true;
}

bool RingBuffer_Pop(RingBuffer_t *rb, uint8_t *byte) {
    if (rb->head == rb->tail) return false;
    *byte = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) & (RING_BUFFER_SIZE - 1);
    return true;
}

bool RingBuffer_IsEmpty(const RingBuffer_t *rb) {
    return (rb->head == rb->tail);
}
