/* Growable array of fixed-size elements, stored by value. */
#ifndef CSF_VECTOR_H
#define CSF_VECTOR_H

#include <stddef.h>

#include "csf/csf_status.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    void *data;
    size_t size;
    size_t capacity;
    size_t elem_size;
} csf_vector_t;

csf_status_t csf_vector_init(csf_vector_t *vec, size_t elem_size);
void csf_vector_free(csf_vector_t *vec);
csf_status_t csf_vector_reserve(csf_vector_t *vec, size_t capacity);
/* elem must not point into the vector itself: growing may move the storage. */
csf_status_t csf_vector_push(csf_vector_t *vec, const void *elem);
/* out may be NULL to discard the element. */
csf_status_t csf_vector_pop(csf_vector_t *vec, void *out);
/* Returns NULL when out of range. The pointer is valid until the next push/reserve. */
void *csf_vector_at(const csf_vector_t *vec, size_t index);
/* Removes one element and keeps the order of the others. */
csf_status_t csf_vector_remove(csf_vector_t *vec, size_t index);

#ifdef __cplusplus
}
#endif

#endif /* CSF_VECTOR_H */
