# Builder

**Assemble a complex object step by step, then produce it in one go.**

`csf_frame_builder_t` builds a serial protocol frame. You set only the parts you need, and the
builder works out the length and checksum.

```text
0x02 | address | command | length | payload (0 to 64 bytes) | checksum (2 bytes, high byte first)
```

## Use case

A controller sends commands to devices over a serial line such as RS-485. Every message needs the
same start byte, length and checksum. The builder keeps that layout in one place, so the rest of
the code cannot get it wrong.

**Use it when**

- an object has several optional parts or defaults
- parts must be combined in a fixed layout
- you want one error check instead of one per step

**Skip it when** a struct initialiser or a function with two or three arguments is enough.

## How to integrate

1. Create a `csf_frame_builder_t` and call `csf_frame_builder_init`. The defaults are address 0,
   command 0, an empty payload and CRC-16.
2. Call the steps you need, in any order. Each payload call appends to the payload.
3. Call `csf_frame_builder_build` with an output buffer and check its status.
4. Send the number of bytes it reports from the buffer.

```c
#include <stdio.h>

#include "csf/csf_builder.h"

int main(void)
{
    const uint8_t setpoint[] = {0x10, 0x20};
    uint8_t frame[CSF_FRAME_MAX_PAYLOAD + CSF_FRAME_OVERHEAD];
    size_t frame_len = 0;

    csf_frame_builder_t builder;
    csf_frame_builder_init(&builder);
    csf_frame_builder_address(&builder, 0x01);
    csf_frame_builder_command(&builder, 0x03);
    csf_frame_builder_payload(&builder, setpoint, sizeof(setpoint));

    csf_status_t status = csf_frame_builder_build(&builder, frame, sizeof(frame), &frame_len);
    if (status != CSF_OK) {
        printf("build failed: %s\n", csf_status_str(status));
        return 1;
    }
    for (size_t i = 0; i < frame_len; i++) { /* replace with your UART send */
        printf("%02X ", (unsigned)frame[i]);
    }
    printf("\n");
    return 0;
}
```

Output:

```text
02 01 03 02 10 20 69 F0
```

Each step returns the builder, so you can also nest the calls. To use another checksum, call
`csf_frame_builder_checksum(&builder, &CSF_CHECKSUM_XOR8)`; see [Strategy](strategy.md).

### Match your own protocol

Change the layout in `csf_frame_builder_build` in `patterns/src/csf_builder.c`, and the constants
in the header. Code that uses the builder stays the same.

## Watch out for

- The steps do not report errors. The first error is remembered and returned by
  `csf_frame_builder_build`, so always check that result.
- A buffer of `CSF_FRAME_MAX_PAYLOAD + CSF_FRAME_OVERHEAD` bytes fits any frame. A buffer that is
  too small gives `CSF_ERR_RANGE`.
- Call `csf_frame_builder_init` again before building an unrelated frame, or the old payload is
  kept.

## See also

[Header](../../patterns/include/csf/csf_builder.h) ·
[Diagrams](../../patterns/design/csf_builder.puml) ·
[Tests](../../tests/patterns/test_builder.c)
