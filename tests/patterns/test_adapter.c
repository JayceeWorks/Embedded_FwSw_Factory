#include "csf/csf_adapter.h"
#include "csf_test.h"

typedef struct {
    int tenths;
    int result;
} fake_device_t;

static int fake_read(void *device, int *tenths_fahrenheit)
{
    const fake_device_t *fake = device;
    *tenths_fahrenheit = fake->tenths;
    return fake->result;
}

CSF_TEST(converts_units)
{
    fake_device_t device = {2120, 0};
    csf_fahrenheit_adapter_t adapter;
    csf_thermometer_t thermometer = csf_fahrenheit_adapter_init(&adapter, fake_read, &device);
    int32_t out = 0;
    ASSERT_INT_EQ(CSF_OK, csf_thermometer_read(&thermometer, &out));
    ASSERT_INT_EQ(100000, out);
    device.tenths = -400;
    ASSERT_INT_EQ(CSF_OK, csf_thermometer_read(&thermometer, &out));
    ASSERT_INT_EQ(-40000, out);
}

CSF_TEST(translates_driver_errors)
{
    fake_device_t device = {2120, -1};
    csf_fahrenheit_adapter_t adapter;
    csf_thermometer_t thermometer = csf_fahrenheit_adapter_init(&adapter, fake_read, &device);
    int32_t out = 5;
    ASSERT_INT_EQ(CSF_ERR_REJECTED, csf_thermometer_read(&thermometer, &out));
    ASSERT_INT_EQ(5, out);
}

int main(void)
{
    CSF_RUN(converts_units);
    CSF_RUN(translates_driver_errors);
    return csf_test_summary();
}
