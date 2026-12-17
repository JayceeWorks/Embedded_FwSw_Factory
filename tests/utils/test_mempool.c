#include <string.h>

#include "csf/csf_mempool.h"
#include "csf_test.h"

CSF_TEST(allocates_every_block_then_fails)
{
    csf_mempool_align_t storage[6];
    csf_mempool_t pool;
    void *blocks[3];
    /* 10 bytes round up to 2 alignment units, so 6 units hold 3 blocks. */
    ASSERT_INT_EQ(CSF_OK, csf_mempool_init(&pool, storage, sizeof(storage), 10));
    ASSERT_INT_EQ(3, pool.block_count);
    for (int i = 0; i < 3; i++) {
        blocks[i] = csf_mempool_alloc(&pool);
        ASSERT_NOT_NULL(blocks[i]);
        memset(blocks[i], i + 1, 10);
    }
    ASSERT_NULL(csf_mempool_alloc(&pool));
    for (int i = 0; i < 3; i++) {
        const unsigned char *bytes = blocks[i];
        ASSERT_INT_EQ(i + 1, bytes[0]); /* blocks do not overlap */
        ASSERT_INT_EQ(i + 1, bytes[9]);
    }
}

CSF_TEST(freed_block_is_reused)
{
    csf_mempool_align_t storage[1];
    csf_mempool_t pool;
    (void)csf_mempool_init(&pool, storage, sizeof(storage), 1);
    void *block = csf_mempool_alloc(&pool);
    ASSERT_INT_EQ(CSF_OK, csf_mempool_free(&pool, block));
    ASSERT_INT_EQ(1, pool.free_count);
    ASSERT_TRUE(csf_mempool_alloc(&pool) == block);
}

CSF_TEST(foreign_pointers_are_rejected)
{
    csf_mempool_align_t storage[4];
    csf_mempool_t pool;
    int outside = 0;
    (void)csf_mempool_init(&pool, storage, sizeof(storage), sizeof(storage[0]));
    char *block = csf_mempool_alloc(&pool);
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_mempool_free(&pool, &outside));
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_mempool_free(&pool, block + 1));
    ASSERT_INT_EQ(CSF_ERR_NULL, csf_mempool_free(&pool, NULL));
}

CSF_TEST(bad_storage_is_rejected)
{
    csf_mempool_align_t storage[2];
    csf_mempool_t pool;
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_mempool_init(&pool, storage, sizeof(storage), 100));
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_mempool_init(&pool, storage, sizeof(storage), 0));
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_mempool_init(&pool, (char *)storage + 1, 15, 1));
}

int main(void)
{
    CSF_RUN(allocates_every_block_then_fails);
    CSF_RUN(freed_block_is_reused);
    CSF_RUN(foreign_pointers_are_rejected);
    CSF_RUN(bad_storage_is_rejected);
    return csf_test_summary();
}
