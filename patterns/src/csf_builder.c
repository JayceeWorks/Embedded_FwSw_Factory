#include "csf/csf_builder.h"

#include <string.h>

csf_frame_builder_t *csf_frame_builder_init(csf_frame_builder_t *builder)
{
    memset(builder, 0, sizeof(*builder));
    builder->checksum = &CSF_CHECKSUM_CRC16;
    builder->error = CSF_OK;
    return builder;
}

csf_frame_builder_t *csf_frame_builder_address(csf_frame_builder_t *builder, uint8_t address)
{
    builder->address = address;
    return builder;
}

csf_frame_builder_t *csf_frame_builder_command(csf_frame_builder_t *builder, uint8_t command)
{
    builder->command = command;
    return builder;
}

csf_frame_builder_t *csf_frame_builder_payload(csf_frame_builder_t *builder, const void *data,
                                               size_t len)
{
    if (builder->error != CSF_OK || len == 0) {
        return builder;
    }
    if (data == NULL) {
        builder->error = CSF_ERR_NULL;
    } else if (len > CSF_FRAME_MAX_PAYLOAD - builder->payload_len) {
        builder->error = CSF_ERR_FULL;
    } else {
        memcpy(builder->payload + builder->payload_len, data, len);
        builder->payload_len += len;
    }
    return builder;
}

csf_frame_builder_t *csf_frame_builder_checksum(csf_frame_builder_t *builder,
                                                const csf_checksum_strategy_t *strategy)
{
    if (builder->error != CSF_OK) {
        return builder;
    }
    if (strategy == NULL) {
        builder->error = CSF_ERR_NULL;
    } else {
        builder->checksum = strategy;
    }
    return builder;
}

csf_status_t csf_frame_builder_build(const csf_frame_builder_t *builder, uint8_t *out,
                                     size_t out_size, size_t *out_len)
{
    if (builder == NULL || out == NULL || out_len == NULL) {
        return CSF_ERR_NULL;
    }
    if (builder->error != CSF_OK) {
        return builder->error;
    }
    size_t total = builder->payload_len + CSF_FRAME_OVERHEAD;
    if (out_size < total) {
        return CSF_ERR_RANGE;
    }
    out[0] = CSF_FRAME_START;
    out[1] = builder->address;
    out[2] = builder->command;
    out[3] = (uint8_t)builder->payload_len;
    memcpy(out + 4, builder->payload, builder->payload_len);

    uint16_t checksum = 0;
    csf_status_t status =
        csf_checksum(builder->checksum, out + 1, builder->payload_len + 3, &checksum);
    if (status != CSF_OK) {
        return status;
    }
    out[total - 2] = (uint8_t)(checksum >> 8);
    out[total - 1] = (uint8_t)(checksum & 0xFFu);
    *out_len = total;
    return CSF_OK;
}
