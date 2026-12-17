/* Fixed-block allocator over caller-provided storage: O(1) alloc and free, no
 * fragmentation. Not synchronised. Freeing a block twice is undefined behaviour. */
#ifndef CSF_MEMPOOL_H
#define CSF_MEMPOOL_H

#include <stddef.h>

#include "csf/csf_status.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Declare storage as an array of this type to get suitable alignment. */
typedef union {
    long long ll;
    double d;
    void *p;
} csf_mempool_align_t;

typedef struct {
    unsigned char *storage;
    size_t block_size; /* requested size rounded up for alignment */
    size_t block_count;
    size_t free_count;
    void *free_list;
} csf_mempool_t;

/* Returns CSF_ERR_RANGE if storage is misaligned or too small for one block. */
csf_status_t csf_mempool_init(csf_mempool_t *pool, void *storage, size_t storage_size,
                              size_t block_size);
/* Returns NULL when the pool is exhausted. Contents are uninitialised. */
void *csf_mempool_alloc(csf_mempool_t *pool);
/* Returns CSF_ERR_RANGE if block is not a block of this pool. */
csf_status_t csf_mempool_free(csf_mempool_t *pool, void *block);

#ifdef __cplusplus
}
#endif

#endif /* CSF_MEMPOOL_H */
