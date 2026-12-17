# Singleton

**Make sure there is exactly one instance of something, reachable from anywhere.**

`csf_config_instance()` always returns the same configuration object. Its struct is hidden inside
the `.c` file, so no other code can create a second one.

## Use case

The device name and log verbosity are set once at start-up and needed by many modules. A single
shared configuration saves passing it through every function.

**Use it when**

- there must be only one, such as the configuration or a hardware peripheral
- many unrelated modules need it

**Skip it when** you only want to avoid passing a pointer. A singleton is global state: it hides
dependencies and can make tests affect each other.

## How to integrate

1. Call `csf_config_instance()` once at start-up, before starting any threads. The first call sets
   the defaults: name `"default"` and verbosity 1.
2. Set your values through the setter functions.
3. In any other module, call `csf_config_instance()` again and read the values.
4. In unit tests, call `csf_config_reset()` before each test.

```c
#include <stdio.h>

#include "csf/csf_singleton.h"

/* Some other module: gets the same object without being passed a pointer. */
static void print_banner(void)
{
    const csf_config_t *config = csf_config_instance();
    printf("device %s, verbosity %d\n", csf_config_name(config), csf_config_verbosity(config));
}

int main(void)
{
    csf_config_t *config = csf_config_instance();
    print_banner();

    csf_status_t status = csf_config_set_name(config, "pump-7");
    if (status != CSF_OK) {
        printf("bad name: %s\n", csf_status_str(status));
        return 1;
    }
    csf_config_set_verbosity(config, 3);
    print_banner();
    return 0;
}
```

Output:

```text
device default, verbosity 1
device pump-7, verbosity 3
```

### Add your own setting

1. Add a field to `struct csf_config` in `patterns/src/csf_singleton.c`.
2. Set its default in `csf_config_reset`.
3. Add a getter and a setter there, and declare them in the header.

## Watch out for

- The first call is not protected against threads, and neither are the setters.
- A name can have up to 31 characters. A longer one gives `CSF_ERR_RANGE` and the old name stays.
- The getters and `csf_config_set_verbosity` do not check for `NULL`.
- Settings are kept in memory only. Saving them is up to your program.

## See also

[Header](../../patterns/include/csf/csf_singleton.h) ·
[Diagrams](../../patterns/design/csf_singleton.puml) ·
[Tests](../../tests/patterns/test_singleton.c)
