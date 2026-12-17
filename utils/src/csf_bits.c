#include "csf/csf_bits.h"

#include <string.h>

uint32_t csf_bit_set(uint32_t value, unsigned bit)
{
    return value | (UINT32_C(1) << bit);
}

uint32_t csf_bit_clear(uint32_t value, unsigned bit)
{
    return value & ~(UINT32_C(1) << bit);
}

uint32_t csf_bit_toggle(uint32_t value, unsigned bit)
{
    return value ^ (UINT32_C(1) << bit);
}

bool csf_bit_test(uint32_t value, unsigned bit)
{
    return ((value >> bit) & 1u) != 0;
}

unsigned csf_bit_count(uint32_t value)
{
    unsigned count = 0;
    while (value != 0) {
        value &= value - 1; /* clears the lowest set bit */
        count++;
    }
    return count;
}

uint32_t csf_bit_rotl(uint32_t value, unsigned count)
{
    count &= 31u;
    /* Masking the right shift avoids the undefined shift by 32 when count is 0. */
    return (value << count) | (value >> ((32u - count) & 31u));
}

uint16_t csf_swap16(uint16_t value)
{
    return (uint16_t)((value >> 8) | (value << 8));
}

uint32_t csf_swap32(uint32_t value)
{
    return (value >> 24) | ((value >> 8) & 0x0000FF00u) | ((value << 8) & 0x00FF0000u) |
           (value << 24);
}

bool csf_is_little_endian(void)
{
    const uint16_t probe = 1;
    unsigned char first = 0;
    memcpy(&first, &probe, 1);
    return first == 1;
}
