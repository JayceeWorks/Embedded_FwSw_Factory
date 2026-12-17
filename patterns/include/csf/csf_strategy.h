/* Strategy (behavioural): checksum algorithms that are interchangeable at run time. */
#ifndef CSF_STRATEGY_H
#define CSF_STRATEGY_H

#include <stddef.h>
#include <stdint.h>

#include "csf/csf_status.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *name;
    uint16_t (*compute)(const uint8_t *data, size_t len);
} csf_checksum_strategy_t;

extern const csf_checksum_strategy_t CSF_CHECKSUM_SUM8;
extern const csf_checksum_strategy_t CSF_CHECKSUM_XOR8;
/* CRC-16/CCITT-FALSE: polynomial 0x1021, initial value 0xFFFF. */
extern const csf_checksum_strategy_t CSF_CHECKSUM_CRC16;

/* data may be NULL only when len is 0. */
csf_status_t csf_checksum(const csf_checksum_strategy_t *strategy, const uint8_t *data, size_t len,
                          uint16_t *out);

#ifdef __cplusplus
}
#endif

#endif /* CSF_STRATEGY_H */
