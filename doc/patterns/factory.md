# Factory

**Create objects by name, so the calling code does not depend on their concrete types.**

You register a name with a create function and a destroy function. After that, any code can ask the
factory for an object by that name.

## Use case

A configuration file says which sensor is fitted, for example `sensor = pressure`. The program
passes that name to the factory. Supporting a new sensor means registering one more entry, not
editing an `if` chain in every place that creates sensors.

**Use it when**

- the type is known only at run time, from a file, a command or a detected device
- you want to add types without changing the code that uses them

**Skip it when** the type is always known at compile time; call its create function directly.

## How to integrate

1. Write a create function that returns the new object or `NULL`, and a matching destroy function.
2. Call `csf_factory_init`, then `csf_factory_register` once for each type at start-up.
3. Create objects with `csf_factory_create`. `arg` is passed to your create function unchanged.
4. Release them with `csf_factory_destroy`, using the **same name**.

Give all objects from one factory a common type or first member, so callers can use them without
knowing which one they got. In this example it is `sensor_t`.

```c
#include <stdio.h>
#include <stdlib.h>

#include "csf/csf_factory.h"

typedef struct {
    const char *unit;
    int channel;
} sensor_t;

static void *create_sensor(const char *unit, const void *arg)
{
    sensor_t *sensor = malloc(sizeof(*sensor));
    if (sensor != NULL) {
        sensor->unit = unit;
        sensor->channel = *(const int *)arg;
    }
    return sensor;
}

static void *create_thermal(const void *arg)
{
    return create_sensor("degC", arg);
}

static void *create_pressure(const void *arg)
{
    return create_sensor("kPa", arg);
}

int main(void)
{
    const csf_factory_product_t thermal = {"thermal", create_thermal, free};
    const csf_factory_product_t pressure = {"pressure", create_pressure, free};
    csf_factory_t factory;
    csf_factory_init(&factory);
    if (csf_factory_register(&factory, &thermal) != CSF_OK ||
        csf_factory_register(&factory, &pressure) != CSF_OK) {
        return 1;
    }

    const char *configured = "pressure"; /* for example, read from a file */
    const int channel = 2;
    void *object = NULL;
    csf_status_t status = csf_factory_create(&factory, configured, &channel, &object);
    if (status != CSF_OK) {
        printf("cannot create %s: %s\n", configured, csf_status_str(status));
        return 1;
    }
    const sensor_t *sensor = object;
    printf("%s sensor on channel %d, unit %s\n", configured, sensor->channel, sensor->unit);

    return (csf_factory_destroy(&factory, configured, object) == CSF_OK) ? 0 : 1;
}
```

Output:

```text
pressure sensor on channel 2, unit kPa
```

## Watch out for

- The factory returns `void *`, so the compiler cannot check that you use the right type.
- The registered name is not copied. Use a string literal, or keep the string alive as long as the
  factory.
- A factory holds up to 16 types. To change that, edit `CSF_FACTORY_MAX_PRODUCTS` in the header.
- An unknown name gives `CSF_ERR_NOT_FOUND`; registering a name twice gives `CSF_ERR_EXISTS`.

## See also

[Header](../../patterns/include/csf/csf_factory.h) ·
[Diagrams](../../patterns/design/csf_factory.puml) ·
[Tests](../../tests/patterns/test_factory.c)
