# State machine

**Describe behaviour that depends on a current state as a table, instead of nested `if` and
`switch` statements.**

Each table row says: in this state, on this event, go to that state. A row can also have a guard,
which may refuse the transition, and an action, which runs when the transition is taken.

## Use case

A motor must start only when its door is closed, and must be reset after a fault before it can run
again. As a table, every allowed transition is visible in one place and easy to review.

| State | Event | Next state | Guard | Action |
| --- | --- | --- | --- | --- |
| Idle | Start | Running | Door closed | Motor on |
| Running | Stop | Idle | | Motor off |
| Running | Fault | Error | | Motor off |
| Error | Reset | Idle | | |

**Use it when**

- the same event means different things at different times
- some sequences must be impossible, as in protocols, machine control or menus

**Skip it when** one boolean flag describes the whole state.

## How to integrate

1. List the states and events as two enums.
2. Write the guards and actions you need. Both receive your `ctx` pointer.
3. Write the transition table as a `static const` array.
4. Call `csf_state_machine_init` with the table, the initial state and your context.
5. Call `csf_state_machine_dispatch` for each event, for example from your main loop.

```c
#include <stdio.h>

#include "csf/csf_state_machine.h"

enum { STATE_IDLE, STATE_RUNNING, STATE_ERROR };
enum { EV_START, EV_STOP, EV_FAULT, EV_RESET };

typedef struct {
    bool door_closed;
    bool motor_on;
} machine_t;

static bool door_is_closed(void *ctx)
{
    return ((const machine_t *)ctx)->door_closed;
}

static void motor_on(void *ctx)
{
    ((machine_t *)ctx)->motor_on = true;
}

static void motor_off(void *ctx)
{
    ((machine_t *)ctx)->motor_on = false;
}

static const csf_transition_t TABLE[] = {
    {STATE_IDLE, EV_START, STATE_RUNNING, door_is_closed, motor_on},
    {STATE_RUNNING, EV_STOP, STATE_IDLE, NULL, motor_off},
    {STATE_RUNNING, EV_FAULT, STATE_ERROR, NULL, motor_off},
    {STATE_ERROR, EV_RESET, STATE_IDLE, NULL, NULL},
};
#define TABLE_LEN (sizeof(TABLE) / sizeof(TABLE[0]))

static void send(csf_state_machine_t *fsm, const machine_t *machine, int event, const char *name)
{
    csf_status_t status = csf_state_machine_dispatch(fsm, event);
    printf("%s: %s, motor %s\n", name, (status == CSF_OK) ? "accepted" : "refused",
           machine->motor_on ? "on" : "off");
}

int main(void)
{
    machine_t machine = {false, false};
    csf_state_machine_t fsm;
    if (csf_state_machine_init(&fsm, TABLE, TABLE_LEN, STATE_IDLE, &machine) != CSF_OK) {
        return 1;
    }

    send(&fsm, &machine, EV_START, "start with door open");
    machine.door_closed = true;
    send(&fsm, &machine, EV_START, "start with door closed");
    send(&fsm, &machine, EV_FAULT, "fault");
    send(&fsm, &machine, EV_START, "start without reset");
    send(&fsm, &machine, EV_RESET, "reset");
    return 0;
}
```

Output:

```text
start with door open: refused, motor off
start with door closed: accepted, motor on
fault: accepted, motor off
start without reset: refused, motor off
reset: accepted, motor off
```

## Watch out for

- Check the result. `CSF_ERR_REJECTED` means a guard refused the event, and `CSF_ERR_NOT_FOUND`
  means the table has no row for it. In both cases the state is unchanged.
- If several rows match, the first one whose guard passes is taken. Put specific rows first.
- The action runs **before** the state changes. Do not dispatch another event from inside an
  action; queue it and dispatch it afterwards.
- The table is not copied, so it must outlive the machine. `static const` takes care of that.

## See also

[Header](../../patterns/include/csf/csf_state_machine.h) ·
[Diagrams](../../patterns/design/csf_state_machine.puml) ·
[Tests](../../tests/patterns/test_state_machine.c)
