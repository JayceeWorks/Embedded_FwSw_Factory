#include "csf/csf_ring_buffer.h"
#include "csf_test.h"

CSF_TEST(fifo_order_survives_wraparound)
{
    int storage[3];
    csf_ring_buffer_t rb;
    int out = 0;
    ASSERT_INT_EQ(CSF_OK, csf_ring_buffer_init(&rb, storage, sizeof(int), 3));
    for (int i = 0; i < 10; i++) {
        int second = i + 100;
        ASSERT_INT_EQ(CSF_OK, csf_ring_buffer_push(&rb, &i));
        ASSERT_INT_EQ(CSF_OK, csf_ring_buffer_push(&rb, &second));
        ASSERT_INT_EQ(CSF_OK, csf_ring_buffer_pop(&rb, &out));
        ASSERT_INT_EQ(i, out);
        ASSERT_INT_EQ(CSF_OK, csf_ring_buffer_pop(&rb, &out));
        ASSERT_INT_EQ(second, out);
    }
}

CSF_TEST(full_and_empty_are_reported)
{
    int storage[2];
    csf_ring_buffer_t rb;
    int value = 5;
    int out = 0;
    (void)csf_ring_buffer_init(&rb, storage, sizeof(int), 2);
    ASSERT_INT_EQ(CSF_ERR_EMPTY, csf_ring_buffer_pop(&rb, &out));
    (void)csf_ring_buffer_push(&rb, &value);
    (void)csf_ring_buffer_push(&rb, &value);
    ASSERT_INT_EQ(CSF_ERR_FULL, csf_ring_buffer_push(&rb, &value));
    ASSERT_INT_EQ(2, rb.size);
}

CSF_TEST(peek_does_not_consume)
{
    int storage[2];
    csf_ring_buffer_t rb;
    int value = 5;
    int out = 0;
    (void)csf_ring_buffer_init(&rb, storage, sizeof(int), 2);
    (void)csf_ring_buffer_push(&rb, &value);
    ASSERT_INT_EQ(CSF_OK, csf_ring_buffer_peek(&rb, &out));
    ASSERT_INT_EQ(5, out);
    ASSERT_INT_EQ(1, rb.size);
}

CSF_TEST(bad_arguments_are_rejected)
{
    int storage[1];
    csf_ring_buffer_t rb;
    ASSERT_INT_EQ(CSF_ERR_NULL, csf_ring_buffer_init(&rb, NULL, sizeof(int), 1));
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_ring_buffer_init(&rb, storage, sizeof(int), 0));
}

int main(void)
{
    CSF_RUN(fifo_order_survives_wraparound);
    CSF_RUN(full_and_empty_are_reported);
    CSF_RUN(peek_does_not_consume);
    CSF_RUN(bad_arguments_are_rejected);
    return csf_test_summary();
}
