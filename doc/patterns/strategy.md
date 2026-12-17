# Strategy

**Choose between interchangeable algorithms at run time.**

Every checksum algorithm is a `csf_checksum_strategy_t`: a name and a function. Code that needs a
checksum takes a strategy as a parameter and does not care which one it gets.

| Strategy | Result | Good for |
| --- | --- | --- |
| `CSF_CHECKSUM_SUM8` | 8 bits | Simple or older protocols |
| `CSF_CHECKSUM_XOR8` | 8 bits | Simple or older protocols |
| `CSF_CHECKSUM_CRC16` | 16 bits | Noisy lines; detects far more errors |

## Use case

A gateway talks to older devices that use an XOR checksum and newer ones that use CRC-16. The
sending code is the same for both, and each device's settings say which strategy to use.

**Use it when**

- several algorithms do the same job and the choice depends on a device, setting or situation
- you want to add an algorithm without changing the code that uses it

**Skip it when** there is only one algorithm and no real prospect of a second.

## How to integrate

1. Choose a built-in strategy, or write your own as shown in the example.
2. Store a `const csf_checksum_strategy_t *` wherever the choice belongs, such as in the device
   settings.
3. Call `csf_checksum` with that pointer.

```c
#include <stdio.h>

#include "csf/csf_strategy.h"

/* Your own algorithm: the two's complement of the sum. */
static uint16_t lrc8(const uint8_t *data, size_t len)
{
    unsigned sum = 0;
    for (size_t i = 0; i < len; i++) {
        sum += data[i];
    }
    return (uint16_t)((0x100u - (sum & 0xFFu)) & 0xFFu);
}

static const csf_checksum_strategy_t CHECKSUM_LRC8 = {"lrc8", lrc8};

int main(void)
{
    const uint8_t message[] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    const csf_checksum_strategy_t *strategies[] = {&CSF_CHECKSUM_SUM8, &CSF_CHECKSUM_XOR8,
                                                   &CSF_CHECKSUM_CRC16, &CHECKSUM_LRC8};

    for (size_t i = 0; i < sizeof(strategies) / sizeof(strategies[0]); i++) {
        uint16_t value = 0;
        if (csf_checksum(strategies[i], message, sizeof(message), &value) != CSF_OK) {
            return 1;
        }
        printf("%s: 0x%04X\n", strategies[i]->name, (unsigned)value);
    }
    return 0;
}
```

Output:

```text
sum8: 0x00DD
xor8: 0x0031
crc16: 0x29B1
lrc8: 0x0023
```

The [Builder](builder.md) uses the same strategies for its frames.

## Watch out for

- Both sides of a connection must use the same strategy.
- CRC-16 has many variants. This one is CRC-16/CCITT-FALSE (polynomial 0x1021, initial value
  0xFFFF), which is not the one Modbus uses.
- Checksums detect accidental errors, not deliberate tampering.

## See also

[Header](../../patterns/include/csf/csf_strategy.h) ·
[Diagrams](../../patterns/design/csf_strategy.puml) ·
[Tests](../../tests/patterns/test_strategy.c)
