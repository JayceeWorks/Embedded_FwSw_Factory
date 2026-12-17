/* Builder (creational): assemble a serial frame step by step.
 *
 * Layout: 0x02 | address | command | length | payload... | checksum (2 bytes, big-endian)
 * The checksum covers everything between the start byte and the checksum itself.
 *
 * Steps return the builder so they can be chained. The first error is remembered, later
 * steps become no-ops, and csf_frame_builder_build reports that error. */
#ifndef CSF_BUILDER_H
#define CSF_BUILDER_H

#include <stddef.h>
#include <stdint.h>

#include "csf/csf_status.h"
#include "csf/csf_strategy.h"

#ifdef __cplusplus
extern "C" {
#endif

#define CSF_FRAME_START 0x02u
#define CSF_FRAME_MAX_PAYLOAD 64
#define CSF_FRAME_OVERHEAD 6

typedef struct {
    uint8_t address;
    uint8_t command;
    uint8_t payload[CSF_FRAME_MAX_PAYLOAD];
    size_t payload_len;
    const csf_checksum_strategy_t *checksum;
    csf_status_t error;
} csf_frame_builder_t;

/* Defaults: address 0, command 0, empty payload, CRC-16. builder must not be NULL. */
csf_frame_builder_t *csf_frame_builder_init(csf_frame_builder_t *builder);
csf_frame_builder_t *csf_frame_builder_address(csf_frame_builder_t *builder, uint8_t address);
csf_frame_builder_t *csf_frame_builder_command(csf_frame_builder_t *builder, uint8_t command);
/* Appends to the payload. */
csf_frame_builder_t *csf_frame_builder_payload(csf_frame_builder_t *builder, const void *data,
                                               size_t len);
csf_frame_builder_t *csf_frame_builder_checksum(csf_frame_builder_t *builder,
                                                const csf_checksum_strategy_t *strategy);
/* Writes the frame to out and its size to out_len. */
csf_status_t csf_frame_builder_build(const csf_frame_builder_t *builder, uint8_t *out,
                                     size_t out_size, size_t *out_len);

#ifdef __cplusplus
}
#endif

#endif /* CSF_BUILDER_H */
