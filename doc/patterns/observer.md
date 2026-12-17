# Observer

**Let one module announce an event to several others without knowing who they are.**

Modules attach a callback to a `csf_subject_t`. When something happens, the subject calls every
attached callback.

## Use case

When a temperature alarm is raised, the display must show it, the logger must record it and the
buzzer must sound. The alarm module only announces the event, so adding or removing a listener
does not change the alarm code.

**Use it when**

- several modules react to the same event
- listeners come and go while the program runs
- a low-level module must inform higher-level ones without depending on them

**Skip it when** there is always exactly one listener; a single callback or a direct call is
clearer.

## How to integrate

1. Put a `csf_subject_t` in the module that produces the events, and call `csf_subject_init`.
2. Define the event numbers, and document what `data` points to for each one.
3. In each listener, write a callback matching `csf_observer_fn` and attach it with
   `csf_subject_attach`. `ctx` is passed back to the callback unchanged.
4. Call `csf_subject_notify` when an event happens.
5. Detach a listener before its `ctx` is destroyed.

```c
#include <stdio.h>

#include "csf/csf_observer.h"

enum { EVENT_OVERHEAT = 1 };

typedef struct {
    int alarms;
} logger_t;

static void on_event_log(void *ctx, int event, const void *data)
{
    logger_t *logger = ctx;
    (void)data;
    if (event == EVENT_OVERHEAT) {
        logger->alarms++;
    }
}

static void on_event_display(void *ctx, int event, const void *data)
{
    (void)ctx;
    if (event == EVENT_OVERHEAT) {
        printf("display: overheat, %d degC\n", *(const int *)data);
    }
}

int main(void)
{
    csf_subject_t alarm;
    logger_t logger = {0};
    csf_subject_init(&alarm);
    if (csf_subject_attach(&alarm, on_event_log, &logger) != CSF_OK ||
        csf_subject_attach(&alarm, on_event_display, NULL) != CSF_OK) {
        return 1;
    }

    const int temperature = 95;
    size_t called = csf_subject_notify(&alarm, EVENT_OVERHEAT, &temperature);
    printf("observers called: %u\n", (unsigned)called);

    (void)csf_subject_detach(&alarm, on_event_display, NULL);
    called = csf_subject_notify(&alarm, EVENT_OVERHEAT, &temperature);
    printf("observers called: %u\n", (unsigned)called);
    printf("logged alarms: %d\n", logger.alarms);
    return 0;
}
```

Output:

```text
display: overheat, 95 degC
observers called: 2
observers called: 1
logged alarms: 2
```

## Watch out for

- Callbacks run inside `csf_subject_notify`, one after another. A slow callback delays the caller
  and the other listeners, so be especially careful when notifying from an interrupt handler.
- Do not rely on the order in which observers are called.
- Treat `data` as valid only during the callback. Copy it if you need it later.
- To detach, pass the same function **and** the same `ctx` used to attach.
- A subject holds up to 8 observers. To change that, edit `CSF_SUBJECT_MAX_OBSERVERS` in the
  header.

## See also

[Header](../../patterns/include/csf/csf_observer.h) ·
[Diagrams](../../patterns/design/csf_observer.puml) ·
[Tests](../../tests/patterns/test_observer.c)
