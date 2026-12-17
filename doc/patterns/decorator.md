# Decorator

**Add behaviour to an object by wrapping it, without changing the object or its users.**

Every writer has the same interface, `csf_writer_t`. A decorator is a writer that does something
extra and passes the data to the writer inside it, so you can stack them.

| Writer | What it does |
| --- | --- |
| `csf_buffer_writer_t` | Stores text in a buffer (the innermost writer) |
| `csf_upper_writer_t` | Converts a-z to upper case, then passes it on |
| `csf_counting_writer_t` | Passes data on and counts the bytes accepted |

## Use case

A device sends text to a display that shows only capital letters, and you also want to measure how
much is sent. Wrapping the output adds both features, and the code that writes text stays the same.

**Use it when**

- you want to combine optional features freely, such as counting, filtering or encrypting
- you cannot or do not want to change the original object

**Skip it when** there is only one fixed combination; a plain function is simpler.

## How to integrate

1. Create the innermost writer with `csf_buffer_writer_init`.
2. Wrap it, passing the writer returned by each `_init` call to the next one.
3. Give the outermost `csf_writer_t *` to your code, which calls `csf_writer_write`.

```c
#include <stdio.h>
#include <string.h>

#include "csf/csf_decorator.h"

/* Application code: does not know how many layers there are. */
static csf_status_t send_text(csf_writer_t *out, const char *text)
{
    return csf_writer_write(out, text, strlen(text));
}

int main(void)
{
    char display[32];
    csf_buffer_writer_t buffer;
    csf_upper_writer_t upper;
    csf_counting_writer_t counter;

    csf_writer_t *out = csf_buffer_writer_init(&buffer, display, sizeof(display));
    out = csf_upper_writer_init(&upper, out);
    out = csf_counting_writer_init(&counter, out);

    if (send_text(out, "pump ") != CSF_OK || send_text(out, "ready") != CSF_OK) {
        return 1;
    }
    printf("%s (%u bytes)\n", display, (unsigned)counter.bytes);
    return 0;
}
```

Output:

```text
PUMP READY (10 bytes)
```

### Write your own writer

Use the same shape for a UART, a file or a new decorator:

1. Define a struct with `csf_writer_t base` as its **first** member. A decorator also needs a
   `csf_writer_t *inner`.
2. Write a function that matches `write` and casts `self` to your struct.
3. Write an `_init` function that sets `base.write` and returns `&writer->base`.

## Watch out for

- `base` must be the first member, because the cast from `csf_writer_t *` relies on it.
- Every layer must stay alive while the outermost writer is in use.
- `csf_upper_writer_t` passes data on in chunks of 32 bytes. If the inner writer fills up, part of
  a long text may already have been written.

## See also

[Header](../../patterns/include/csf/csf_decorator.h) ·
[Diagrams](../../patterns/design/csf_decorator.puml) ·
[Tests](../../tests/patterns/test_decorator.c)
