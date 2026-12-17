/* Adapter (structural): make a driver with an incompatible API usable through the
 * csf_thermometer_t interface that the rest of the application expects. */
#ifndef CSF_ADAPTER_H
#define CSF_ADAPTER_H

#include <stdint.h>

#include "csf/csf_status.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Target interface: temperature in thousandths of a degree Celsius. */
typedef struct {
    csf_status_t (*read_millicelsius)(void *self, int32_t *out);
    void *self;
} csf_thermometer_t;

csf_status_t csf_thermometer_read(const csf_thermometer_t *thermometer, int32_t *out);

/* Adaptee: third-party style driver, tenths of a degree Fahrenheit, 0 means success. */
typedef int (*csf_fahrenheit_read_fn)(void *device, int *tenths_fahrenheit);

typedef struct {
    csf_fahrenheit_read_fn read;
    void *device;
} csf_fahrenheit_adapter_t;

/* The returned interface refers to adapter, which must outlive it. */
csf_thermometer_t csf_fahrenheit_adapter_init(csf_fahrenheit_adapter_t *adapter,
                                              csf_fahrenheit_read_fn read, void *device);

#ifdef __cplusplus
}
#endif

#endif /* CSF_ADAPTER_H */
