#include "csf/csf_mempool.h"

#include <stdint.h>
#include <string.h>

#define BLOCK_ALIGN sizeof(csf_mempool_align_t)

/* A free block stores the pointer to the next free block in its first bytes. */
static void push_free(csf_mempool_t *pool, void *block)
{
    memcpy(block, &pool->free_list, sizeof(pool->free_list));
    pool->free_list = block;
    pool->free_count++;
}

csf_status_t csf_mempool_init(csf_mempool_t *pool, void *storage, size_t storage_size,
                              size_t block_size)
{
    if (pool == NULL || storage == NULL) {
        return CSF_ERR_NULL;
    }
    if (block_size == 0 || block_size > SIZE_MAX - BLOCK_ALIGN ||
        (uintptr_t)storage % _Alignof(csf_mempool_align_t) != 0) {
        return CSF_ERR_RANGE;
    }
    size_t rounded = (block_size + BLOCK_ALIGN - 1) / BLOCK_ALIGN * BLOCK_ALIGN;
    size_t count = storage_size / rounded;
    if (count == 0) {
        return CSF_ERR_RANGE;
    }
    pool->storage = storage;
    pool->block_size = rounded;
    pool->block_count = count;
    pool->free_count = 0;
    pool->free_list = NULL;
    /* Reverse order, so that blocks are handed out from the start of storage. */
    for (size_t i = count; i > 0; i--) {
        push_free(pool, pool->storage + ((i - 1) * rounded));
    }
    return CSF_OK;
}

void *csf_mempool_alloc(csf_mempool_t *pool)
{
    if (pool == NULL || pool->free_list == NULL) {
        return NULL;
    }
    void *block = pool->free_list;
    memcpy(&pool->free_list, block, sizeof(pool->free_list));
    pool->free_count--;
    return block;
}

csf_status_t csf_mempool_free(csf_mempool_t *pool, void *block)
{
    if (pool == NULL || block == NULL) {
        return CSF_ERR_NULL;
    }
    uintptr_t start = (uintptr_t)pool->storage;
    uintptr_t addr = (uintptr_t)block;
    if (addr < start || addr - start >= pool->block_count * pool->block_size ||
        (addr - start) % pool->block_size != 0) {
        return CSF_ERR_RANGE;
    }
    push_free(pool, block);
    return CSF_OK;
}
