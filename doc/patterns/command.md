# Command

**Represent an operation as data, so it can be recorded, undone and redone.**

A `csf_command_t` holds an execute function, an undo function, the object they act on (the
receiver) and one integer argument. A `csf_command_history_t` runs commands and remembers them.

## Use case

An operator changes settings on a machine panel and presses Undo after a mistake. Each change is a
command, so one history handles undo for every setting.

**Use it when**

- users need undo and redo
- you want one place through which every change passes, for example to log it

**Skip it when** an operation cannot be reversed, or nobody will ever need to reverse it.

## How to integrate

1. Write an execute and an undo function for each operation. Return `CSF_OK` on success.
2. Create one `csf_command_history_t` and call `csf_command_history_init`.
3. Make changes through `csf_command_execute` instead of calling your functions directly.
4. Connect your Undo and Redo buttons to `csf_command_undo` and `csf_command_redo`.
5. Call `csf_command_history_free` at the end.

```c
#include <stdio.h>

#include "csf/csf_command.h"

typedef struct {
    int speed;
} motor_t;

static csf_status_t speed_up(void *receiver, int arg)
{
    motor_t *motor = receiver;
    motor->speed += arg;
    return CSF_OK;
}

static csf_status_t speed_down(void *receiver, int arg)
{
    motor_t *motor = receiver;
    motor->speed -= arg;
    return CSF_OK;
}

int main(void)
{
    motor_t motor = {0};
    csf_command_history_t history;
    if (csf_command_history_init(&history) != CSF_OK) {
        return 1;
    }

    const csf_command_t faster = {speed_up, speed_down, &motor, 100};
    (void)csf_command_execute(&history, &faster);
    (void)csf_command_execute(&history, &faster);
    printf("after two commands: %d\n", motor.speed);

    (void)csf_command_undo(&history);
    printf("after undo: %d\n", motor.speed);

    (void)csf_command_redo(&history);
    printf("after redo: %d\n", motor.speed);

    if (csf_command_redo(&history) == CSF_ERR_EMPTY) {
        printf("nothing left to redo\n");
    }
    csf_command_history_free(&history);
    return 0;
}
```

Output:

```text
after two commands: 200
after undo: 100
after redo: 200
nothing left to redo
```

To keep the example short, it ignores some results with `(void)`. Check them in real code.

## Watch out for

- Undo must reverse execute exactly. If execute limits a value to a maximum, subtracting the same
  amount may not restore the old value.
- Running a new command discards everything that could be redone.
- A command that fails is not recorded.
- The command is copied, but the receiver is not. It must outlive the history.
- The history uses heap memory and has no size limit.

## See also

[Header](../../patterns/include/csf/csf_command.h) ·
[Diagrams](../../patterns/design/csf_command.puml) ·
[Tests](../../tests/patterns/test_command.c)
