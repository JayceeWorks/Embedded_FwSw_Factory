#include "csf/csf_strategy.h"
#include "csf_test.h"

static const uint8_t CHECK[] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};

CSF_TEST(each_strategy_gives_its_known_value)
{
    uint16_t out = 0;
    ASSERT_INT_EQ(CSF_OK, csf_checksum(&CSF_CHECKSUM_SUM8, CHECK, sizeof(CHECK), &out));
    ASSERT_INT_EQ(0xDD, out);
    ASSERT_INT_EQ(CSF_OK, csf_checksum(&CSF_CHECKSUM_XOR8, CHECK, sizeof(CHECK), &out));
    ASSERT_INT_EQ(0x31, out);
    /* 0x29B1 is the published check value of CRC-16/CCITT-FALSE. */
    ASSERT_INT_EQ(CSF_OK, csf_checksum(&CSF_CHECKSUM_CRC16, CHECK, sizeof(CHECK), &out));
    ASSERT_INT_EQ(0x29B1, out);
}

static uint16_t length_only(const uint8_t *data, size_t len)
{
    (void)data;
    return (uint16_t)len;
}

CSF_TEST(callers_can_supply_a_strategy)
{
    const csf_checksum_strategy_t custom = {"length", length_only};
    uint16_t out = 0;
    ASSERT_INT_EQ(CSF_OK, csf_checksum(&custom, CHECK, sizeof(CHECK), &out));
    ASSERT_INT_EQ(9, out);
}

CSF_TEST(empty_and_null_input)
{
    uint16_t out = 0;
    ASSERT_INT_EQ(CSF_OK, csf_checksum(&CSF_CHECKSUM_CRC16, NULL, 0, &out));
    ASSERT_INT_EQ(0xFFFF, out);
    ASSERT_INT_EQ(CSF_ERR_NULL, csf_checksum(&CSF_CHECKSUM_CRC16, NULL, 1, &out));
    ASSERT_INT_EQ(CSF_ERR_NULL, csf_checksum(NULL, CHECK, 1, &out));
}

int main(void)
{
    CSF_RUN(each_strategy_gives_its_known_value);
    CSF_RUN(callers_can_supply_a_strategy);
    CSF_RUN(empty_and_null_input);
    return csf_test_summary();
}
