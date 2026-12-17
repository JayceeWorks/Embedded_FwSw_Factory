#include "csf/csf_ring_buffer.h"

#include <stdint.h>
#include <string.h>

csf_status_t csf_ring_buffer_init(csf_ring_buffer_t *rb, void *storage, size_t elem_size,
                                  size_t capacity)
{
    if (rb == NULL || storage == NULL) {
        return CSF_ERR_NULL;
    }
    if (elem_size == 0 || capacity == 0 || capacity > SIZE_MAX / elem_size) {
        return CSF_ERR_RANGE;
    }
    rb->storage = storage;
    rb->elem_size = elem_size;
    rb->capacity = capacity;
    rb->head = 0;
    rb->size = 0;
    return CSF_OK;
}

csf_status_t csf_ring_buffer_push(csf_ring_buffer_t *rb, const void *elem)
{
    if (rb == NULL || elem == NULL) {
        return CSF_ERR_NULL;
    }
    if (rb->size == rb->capacity) {
        return CSF_ERR_FULL;
    }
    size_t tail = (rb->head + rb->size) % rb->capacity;
    memcpy(rb->storage + (tail * rb->elem_size), elem, rb->elem_size);
    rb->size++;
    return CSF_OK;
}

csf_status_t csf_ring_buffer_peek(const csf_ring_buffer_t *rb, void *out)
{
    if (rb == NULL || out == NULL) {
        return CSF_ERR_NULL;
    }
    if (rb->size == 0) {
        return CSF_ERR_EMPTY;
    }
    memcpy(out, rb->storage + (rb->head * rb->elem_size), rb->elem_size);
    return CSF_OK;
}

csf_status_t csf_ring_buffer_pop(csf_ring_buffer_t *rb, void *out)
{
    csf_status_t status = csf_ring_buffer_peek(rb, out);
    if (status == CSF_OK) {
        rb->head = (rb->head + 1) % rb->capacity;
        rb->size--;
    }
    return status;
}
