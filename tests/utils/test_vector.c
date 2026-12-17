#include <stdint.h>

#include "csf/csf_vector.h"
#include "csf_test.h"

CSF_TEST(push_grows_and_keeps_values)
{
    csf_vector_t vec;
    ASSERT_INT_EQ(CSF_OK, csf_vector_init(&vec, sizeof(int)));
    for (int i = 0; i < 100; i++) {
        ASSERT_INT_EQ(CSF_OK, csf_vector_push(&vec, &i));
    }
    ASSERT_INT_EQ(100, vec.size);
    for (int i = 0; i < 100; i++) {
        ASSERT_INT_EQ(i, *(int *)csf_vector_at(&vec, (size_t)i));
    }
    csf_vector_free(&vec);
    ASSERT_INT_EQ(0, vec.size);
}

CSF_TEST(pop_returns_last_then_empty)
{
    csf_vector_t vec;
    int out = 0;
    int value = 7;
    (void)csf_vector_init(&vec, sizeof(int));
    (void)csf_vector_push(&vec, &value);
    ASSERT_INT_EQ(CSF_OK, csf_vector_pop(&vec, &out));
    ASSERT_INT_EQ(7, out);
    ASSERT_INT_EQ(CSF_ERR_EMPTY, csf_vector_pop(&vec, &out));
    csf_vector_free(&vec);
}

CSF_TEST(remove_keeps_order)
{
    csf_vector_t vec;
    (void)csf_vector_init(&vec, sizeof(int));
    for (int i = 0; i < 4; i++) {
        (void)csf_vector_push(&vec, &i);
    }
    ASSERT_INT_EQ(CSF_OK, csf_vector_remove(&vec, 1));
    ASSERT_INT_EQ(3, vec.size);
    ASSERT_INT_EQ(0, *(int *)csf_vector_at(&vec, 0));
    ASSERT_INT_EQ(2, *(int *)csf_vector_at(&vec, 1));
    ASSERT_INT_EQ(3, *(int *)csf_vector_at(&vec, 2));
    ASSERT_INT_EQ(CSF_OK, csf_vector_remove(&vec, 2));
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_vector_remove(&vec, 2));
    csf_vector_free(&vec);
}

CSF_TEST(bad_arguments_are_rejected)
{
    csf_vector_t vec;
    ASSERT_INT_EQ(CSF_ERR_NULL, csf_vector_init(NULL, 4));
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_vector_init(&vec, 0));
    ASSERT_INT_EQ(CSF_OK, csf_vector_init(&vec, 4));
    ASSERT_INT_EQ(CSF_ERR_NULL, csf_vector_push(&vec, NULL));
    ASSERT_NULL(csf_vector_at(&vec, 0));
}

CSF_TEST(reserve_detects_size_overflow)
{
    csf_vector_t vec;
    (void)csf_vector_init(&vec, 8);
    ASSERT_INT_EQ(CSF_ERR_NOMEM, csf_vector_reserve(&vec, (SIZE_MAX / 8) + 1));
    ASSERT_INT_EQ(0, vec.capacity);
}

int main(void)
{
    CSF_RUN(push_grows_and_keeps_values);
    CSF_RUN(pop_returns_last_then_empty);
    CSF_RUN(remove_keeps_order);
    CSF_RUN(bad_arguments_are_rejected);
    CSF_RUN(reserve_detects_size_overflow);
    return csf_test_summary();
}
