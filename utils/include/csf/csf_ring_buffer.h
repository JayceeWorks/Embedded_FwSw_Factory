/* Fixed-capacity FIFO queue over caller-provided storage (no malloc).
 * Not synchronised: add locking for use across threads or interrupts. */
#ifndef CSF_RING_BUFFER_H
#define CSF_RING_BUFFER_H

#include <stddef.h>

#include "csf/csf_status.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    unsigned char *storage;
    size_t elem_size;
    size_t capacity;
    size_t head; /* index of the oldest element */
    size_t size;
} csf_ring_buffer_t;

/* storage must hold at least elem_size * capacity bytes and outlive the buffer. */
csf_status_t csf_ring_buffer_init(csf_ring_buffer_t *rb, void *storage, size_t elem_size,
                                  size_t capacity);
/* Returns CSF_ERR_FULL instead of overwriting old data. */
csf_status_t csf_ring_buffer_push(csf_ring_buffer_t *rb, const void *elem);
csf_status_t csf_ring_buffer_pop(csf_ring_buffer_t *rb, void *out);
csf_status_t csf_ring_buffer_peek(const csf_ring_buffer_t *rb, void *out);

#ifdef __cplusplus
}
#endif

#endif /* CSF_RING_BUFFER_H */
