#include "csf/csf_state_machine.h"

csf_status_t csf_state_machine_init(csf_state_machine_t *machine, const csf_transition_t *table,
                                    size_t table_len, int initial_state, void *ctx)
{
    if (machine == NULL || table == NULL) {
        return CSF_ERR_NULL;
    }
    machine->table = table;
    machine->table_len = table_len;
    machine->state = initial_state;
    machine->ctx = ctx;
    return CSF_OK;
}

csf_status_t csf_state_machine_dispatch(csf_state_machine_t *machine, int event)
{
    if (machine == NULL) {
        return CSF_ERR_NULL;
    }
    csf_status_t result = CSF_ERR_NOT_FOUND;
    for (size_t i = 0; i < machine->table_len; i++) {
        const csf_transition_t *transition = &machine->table[i];
        if (transition->from != machine->state || transition->event != event) {
            continue;
        }
        if (transition->guard != NULL && !transition->guard(machine->ctx)) {
            result = CSF_ERR_REJECTED;
            continue;
        }
        if (transition->action != NULL) {
            transition->action(machine->ctx);
        }
        machine->state = transition->to;
        return CSF_OK;
    }
    return result;
}
