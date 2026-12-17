#include "csf/csf_strategy.h"

static uint16_t sum8(const uint8_t *data, size_t len)
{
    unsigned sum = 0;
    for (size_t i = 0; i < len; i++) {
        sum += data[i];
    }
    return (uint16_t)(sum & 0xFFu);
}

static uint16_t xor8(const uint8_t *data, size_t len)
{
    unsigned value = 0;
    for (size_t i = 0; i < len; i++) {
        value ^= data[i];
    }
    return (uint16_t)value;
}

static uint16_t crc16(const uint8_t *data, size_t len)
{
    unsigned crc = 0xFFFFu;
    for (size_t i = 0; i < len; i++) {
        crc ^= (unsigned)data[i] << 8;
        for (int bit = 0; bit < 8; bit++) {
            crc = ((crc & 0x8000u) != 0) ? ((crc << 1) ^ 0x1021u) : (crc << 1);
            crc &= 0xFFFFu;
        }
    }
    return (uint16_t)crc;
}

const csf_checksum_strategy_t CSF_CHECKSUM_SUM8 = {"sum8", sum8};
const csf_checksum_strategy_t CSF_CHECKSUM_XOR8 = {"xor8", xor8};
const csf_checksum_strategy_t CSF_CHECKSUM_CRC16 = {"crc16", crc16};

csf_status_t csf_checksum(const csf_checksum_strategy_t *strategy, const uint8_t *data, size_t len,
                          uint16_t *out)
{
    if (strategy == NULL || strategy->compute == NULL || out == NULL || (data == NULL && len > 0)) {
        return CSF_ERR_NULL;
    }
    *out = strategy->compute(data, len);
    return CSF_OK;
}
