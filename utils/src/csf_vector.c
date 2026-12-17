#include "csf/csf_vector.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 8u

static unsigned char *slot(const csf_vector_t *vec, size_t index)
{
    return (unsigned char *)vec->data + (index * vec->elem_size);
}

csf_status_t csf_vector_init(csf_vector_t *vec, size_t elem_size)
{
    if (vec == NULL) {
        return CSF_ERR_NULL;
    }
    if (elem_size == 0) {
        return CSF_ERR_RANGE;
    }
    vec->data = NULL;
    vec->size = 0;
    vec->capacity = 0;
    vec->elem_size = elem_size;
    return CSF_OK;
}

void csf_vector_free(csf_vector_t *vec)
{
    if (vec != NULL) {
        free(vec->data);
        vec->data = NULL;
        vec->size = 0;
        vec->capacity = 0;
    }
}

csf_status_t csf_vector_reserve(csf_vector_t *vec, size_t capacity)
{
    if (vec == NULL) {
        return CSF_ERR_NULL;
    }
    if (capacity <= vec->capacity) {
        return CSF_OK;
    }
    if (capacity > SIZE_MAX / vec->elem_size) {
        return CSF_ERR_NOMEM;
    }
    void *data = realloc(vec->data, capacity * vec->elem_size);
    if (data == NULL) {
        return CSF_ERR_NOMEM;
    }
    vec->data = data;
    vec->capacity = capacity;
    return CSF_OK;
}

csf_status_t csf_vector_push(csf_vector_t *vec, const void *elem)
{
    if (vec == NULL || elem == NULL) {
        return CSF_ERR_NULL;
    }
    if (vec->size == vec->capacity) {
        if (vec->capacity > SIZE_MAX / 2) {
            return CSF_ERR_NOMEM;
        }
        size_t grown = (vec->capacity == 0) ? INITIAL_CAPACITY : vec->capacity * 2;
        csf_status_t status = csf_vector_reserve(vec, grown);
        if (status != CSF_OK) {
            return status;
        }
    }
    memcpy(slot(vec, vec->size), elem, vec->elem_size);
    vec->size++;
    return CSF_OK;
}

csf_status_t csf_vector_pop(csf_vector_t *vec, void *out)
{
    if (vec == NULL) {
        return CSF_ERR_NULL;
    }
    if (vec->size == 0) {
        return CSF_ERR_EMPTY;
    }
    vec->size--;
    if (out != NULL) {
        memcpy(out, slot(vec, vec->size), vec->elem_size);
    }
    return CSF_OK;
}

void *csf_vector_at(const csf_vector_t *vec, size_t index)
{
    if (vec == NULL || index >= vec->size) {
        return NULL;
    }
    return slot(vec, index);
}

csf_status_t csf_vector_remove(csf_vector_t *vec, size_t index)
{
    if (vec == NULL) {
        return CSF_ERR_NULL;
    }
    if (index >= vec->size) {
        return CSF_ERR_RANGE;
    }
    size_t tail = vec->size - index - 1;
    if (tail > 0) {
        memmove(slot(vec, index), slot(vec, index + 1), tail * vec->elem_size);
    }
    vec->size--;
    return CSF_OK;
}
