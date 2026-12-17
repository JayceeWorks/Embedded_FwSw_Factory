#include "csf/csf_adapter.h"

#include <stddef.h>

csf_status_t csf_thermometer_read(const csf_thermometer_t *thermometer, int32_t *out)
{
    if (thermometer == NULL || thermometer->read_millicelsius == NULL || out == NULL) {
        return CSF_ERR_NULL;
    }
    return thermometer->read_millicelsius(thermometer->self, out);
}

static csf_status_t fahrenheit_read(void *self, int32_t *out)
{
    const csf_fahrenheit_adapter_t *adapter = self;
    int tenths = 0;
    if (adapter->read == NULL) {
        return CSF_ERR_NULL;
    }
    if (adapter->read(adapter->device, &tenths) != 0) {
        return CSF_ERR_REJECTED;
    }
    /* mC = (tenths/10 - 32) * 5/9 * 1000 = (tenths - 320) * 500 / 9 */
    *out = (int32_t)(((int64_t)tenths - 320) * 500 / 9);
    return CSF_OK;
}

csf_thermometer_t csf_fahrenheit_adapter_init(csf_fahrenheit_adapter_t *adapter,
                                              csf_fahrenheit_read_fn read, void *device)
{
    adapter->read = read;
    adapter->device = device;
    csf_thermometer_t thermometer = {fahrenheit_read, adapter};
    return thermometer;
}
