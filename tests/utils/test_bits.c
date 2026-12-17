#include <string.h>

#include "csf/csf_bits.h"
#include "csf_test.h"

CSF_TEST(single_bit_operations)
{
    ASSERT_TRUE(csf_bit_set(0, 31) == 0x80000000u);
    ASSERT_TRUE(csf_bit_clear(0xFFu, 0) == 0xFEu);
    ASSERT_TRUE(csf_bit_toggle(0x5u, 1) == 0x7u);
    ASSERT_TRUE(csf_bit_test(0x80000000u, 31));
    ASSERT_FALSE(csf_bit_test(0x80000000u, 30));
}

CSF_TEST(count)
{
    ASSERT_INT_EQ(0, csf_bit_count(0));
    ASSERT_INT_EQ(3, csf_bit_count(0x80000101u));
    ASSERT_INT_EQ(32, csf_bit_count(0xFFFFFFFFu));
}

CSF_TEST(rotate)
{
    ASSERT_TRUE(csf_bit_rotl(0x80000001u, 1) == 0x00000003u);
    ASSERT_TRUE(csf_bit_rotl(0x12345678u, 0) == 0x12345678u);
    ASSERT_TRUE(csf_bit_rotl(0x12345678u, 32) == 0x12345678u);
}

CSF_TEST(byte_swap)
{
    ASSERT_INT_EQ(0x3412, csf_swap16(0x1234));
    ASSERT_TRUE(csf_swap32(0x12345678u) == 0x78563412u);
}

CSF_TEST(endianness_matches_memory_layout)
{
    const uint32_t value = 0x01020304u;
    unsigned char bytes[4];
    memcpy(bytes, &value, sizeof(bytes));
    ASSERT_INT_EQ(csf_is_little_endian() ? 4 : 1, bytes[0]);
}

int main(void)
{
    CSF_RUN(single_bit_operations);
    CSF_RUN(count);
    CSF_RUN(rotate);
    CSF_RUN(byte_swap);
    CSF_RUN(endianness_matches_memory_layout);
    return csf_test_summary();
}
