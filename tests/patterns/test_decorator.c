#include "csf/csf_decorator.h"
#include "csf_test.h"

CSF_TEST(decorators_stack)
{
    char text[64];
    csf_buffer_writer_t buffer;
    csf_upper_writer_t upper;
    csf_counting_writer_t counting;
    csf_writer_t *writer = csf_buffer_writer_init(&buffer, text, sizeof(text));
    writer = csf_upper_writer_init(&upper, writer);
    writer = csf_counting_writer_init(&counting, writer);

    /* Longer than one internal chunk of the upper-case decorator. */
    ASSERT_INT_EQ(CSF_OK, csf_writer_write(writer, "abcdefghijklmnopqrstuvwxyz 0123456789", 37));
    ASSERT_INT_EQ(CSF_OK, csf_writer_write(writer, "!", 1));
    ASSERT_STR_EQ("ABCDEFGHIJKLMNOPQRSTUVWXYZ 0123456789!", text);
    ASSERT_INT_EQ(38, counting.bytes);
}

CSF_TEST(inner_error_reaches_the_caller)
{
    char text[4];
    csf_buffer_writer_t buffer;
    csf_counting_writer_t counting;
    csf_writer_t *writer = csf_buffer_writer_init(&buffer, text, sizeof(text));
    writer = csf_counting_writer_init(&counting, writer);
    ASSERT_INT_EQ(CSF_ERR_FULL, csf_writer_write(writer, "abcd", 4));
    ASSERT_INT_EQ(0, counting.bytes);
    ASSERT_INT_EQ(CSF_OK, csf_writer_write(writer, "abc", 3));
    ASSERT_STR_EQ("abc", text);
    ASSERT_INT_EQ(CSF_ERR_NULL, csf_writer_write(writer, NULL, 1));
}

int main(void)
{
    CSF_RUN(decorators_stack);
    CSF_RUN(inner_error_reaches_the_caller);
    return csf_test_summary();
}
