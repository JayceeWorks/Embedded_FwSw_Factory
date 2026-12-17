#include <string.h>

#include "csf/csf_builder.h"
#include "csf_test.h"

CSF_TEST(steps_build_a_frame)
{
    /* sum8 of 10 20 03 41 42 43 = 0xF9 */
    const uint8_t expected[] = {0x02, 0x10, 0x20, 0x03, 'A', 'B', 'C', 0x00, 0xF9};
    csf_frame_builder_t builder;
    uint8_t frame[32];
    size_t len = 0;

    csf_frame_builder_command(csf_frame_builder_address(csf_frame_builder_init(&builder), 0x10),
                              0x20);
    csf_frame_builder_checksum(&builder, &CSF_CHECKSUM_SUM8);
    csf_frame_builder_payload(csf_frame_builder_payload(&builder, "AB", 2), "C", 1);

    ASSERT_INT_EQ(CSF_OK, csf_frame_builder_build(&builder, frame, sizeof(frame), &len));
    ASSERT_INT_EQ(sizeof(expected), len);
    ASSERT_TRUE(memcmp(expected, frame, len) == 0);
}

CSF_TEST(payload_limit_is_exact_and_first_error_sticks)
{
    csf_frame_builder_t builder;
    uint8_t data[CSF_FRAME_MAX_PAYLOAD] = {0};
    uint8_t frame[CSF_FRAME_MAX_PAYLOAD + CSF_FRAME_OVERHEAD];
    size_t len = 0;

    csf_frame_builder_payload(csf_frame_builder_init(&builder), data, sizeof(data));
    ASSERT_INT_EQ(CSF_OK, csf_frame_builder_build(&builder, frame, sizeof(frame), &len));
    ASSERT_INT_EQ(sizeof(frame), len);

    csf_frame_builder_payload(&builder, data, 1);
    csf_frame_builder_checksum(&builder, NULL);
    ASSERT_INT_EQ(CSF_ERR_FULL, csf_frame_builder_build(&builder, frame, sizeof(frame), &len));
}

CSF_TEST(small_output_buffer_is_rejected)
{
    csf_frame_builder_t builder;
    uint8_t frame[CSF_FRAME_OVERHEAD - 1];
    size_t len = 0;
    csf_frame_builder_init(&builder);
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_frame_builder_build(&builder, frame, sizeof(frame), &len));
    ASSERT_INT_EQ(0, len);
}

int main(void)
{
    CSF_RUN(steps_build_a_frame);
    CSF_RUN(payload_limit_is_exact_and_first_error_sticks);
    CSF_RUN(small_output_buffer_is_rejected);
    return csf_test_summary();
}
