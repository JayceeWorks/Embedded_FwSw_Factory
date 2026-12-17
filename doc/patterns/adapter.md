# Adapter

**Use a driver or library through the interface your application already expects.**

The application reads temperature through `csf_thermometer_t`, in thousandths of a degree Celsius.
The adapter makes a driver that reports tenths of a degree Fahrenheit fit that interface.

## Use case

Your product replaces a Celsius sensor with one whose vendor driver returns Fahrenheit. With an
adapter, the conversion lives in one place and the code that uses the temperature does not change.

**Use it when**

- you cannot or do not want to change the other API
- you want to support several devices behind one interface
- you want to replace hardware with a fake in tests

**Skip it when** you own both sides and can simply change one to match.

## How to integrate

1. Write a read function for your device that matches `csf_fahrenheit_read_fn`. Return 0 for
   success.
2. Create a `csf_fahrenheit_adapter_t` and pass it to `csf_fahrenheit_adapter_init`.
3. Give the returned `csf_thermometer_t` to the application code.
4. Read with `csf_thermometer_read`.

```c
#include <stdio.h>

#include "csf/csf_adapter.h"

typedef struct {
    int raw; /* tenths of a degree Fahrenheit */
} vendor_sensor_t;

/* The vendor API that does not match ours. */
static int vendor_read(void *device, int *tenths_fahrenheit)
{
    const vendor_sensor_t *sensor = device;
    *tenths_fahrenheit = sensor->raw;
    return 0;
}

/* Application code: knows only csf_thermometer_t. */
static void show_temperature(const csf_thermometer_t *thermometer)
{
    int32_t millicelsius = 0;
    csf_status_t status = csf_thermometer_read(thermometer, &millicelsius);
    if (status != CSF_OK) {
        printf("read failed: %s\n", csf_status_str(status));
        return;
    }
    printf("%ld mC\n", (long)millicelsius);
}

int main(void)
{
    vendor_sensor_t sensor = {725}; /* 72.5 F */
    csf_fahrenheit_adapter_t adapter;
    csf_thermometer_t thermometer = csf_fahrenheit_adapter_init(&adapter, vendor_read, &sensor);
    show_temperature(&thermometer);
    return 0;
}
```

Output:

```text
22500 mC
```

### Adapt a different device

For a device that does not report Fahrenheit, write your own adapter: a struct holding the device,
and a function matching `read_millicelsius` that converts its value. Then fill in a
`csf_thermometer_t` with that function and a pointer to your struct.

## Watch out for

- The thermometer points to the adapter, so the adapter must outlive it. Do not return a
  thermometer whose adapter is a local variable.
- Any driver failure becomes `CSF_ERR_REJECTED`; the driver's own error code is lost.

## See also

[Header](../../patterns/include/csf/csf_adapter.h) ·
[Diagrams](../../patterns/design/csf_adapter.puml) ·
[Tests](../../tests/patterns/test_adapter.c)
