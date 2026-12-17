/* Bit manipulation and byte order helpers. Bit numbers must be 0..31. */
#ifndef CSF_BITS_H
#define CSF_BITS_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

uint32_t csf_bit_set(uint32_t value, unsigned bit);
uint32_t csf_bit_clear(uint32_t value, unsigned bit);
uint32_t csf_bit_toggle(uint32_t value, unsigned bit);
bool csf_bit_test(uint32_t value, unsigned bit);
/* Number of bits set to 1. */
unsigned csf_bit_count(uint32_t value);
/* Rotates left; count may be any value. */
uint32_t csf_bit_rotl(uint32_t value, unsigned count);
uint16_t csf_swap16(uint16_t value);
uint32_t csf_swap32(uint32_t value);
bool csf_is_little_endian(void);

#ifdef __cplusplus
}
#endif

#endif /* CSF_BITS_H */
