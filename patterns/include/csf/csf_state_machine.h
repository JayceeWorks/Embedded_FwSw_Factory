/* State (behavioural): finite state machine driven by a constant transition table. */
#ifndef CSF_STATE_MACHINE_H
#define CSF_STATE_MACHINE_H

#include <stdbool.h>
#include <stddef.h>

#include "csf/csf_status.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int from;
    int event;
    int to;
    bool (*guard)(void *ctx);  /* optional: return false to refuse this transition */
    void (*action)(void *ctx); /* optional: runs before the state changes */
} csf_transition_t;

typedef struct {
    const csf_transition_t *table;
    size_t table_len;
    int state;
    void *ctx;
} csf_state_machine_t;

/* table is not copied and must outlive the machine. */
csf_status_t csf_state_machine_init(csf_state_machine_t *machine, const csf_transition_t *table,
                                    size_t table_len, int initial_state, void *ctx);
/* Takes the first matching transition whose guard passes. Otherwise the state is unchanged and
 * the result is CSF_ERR_REJECTED (guards refused) or CSF_ERR_NOT_FOUND (no such transition). */
csf_status_t csf_state_machine_dispatch(csf_state_machine_t *machine, int event);

#ifdef __cplusplus
}
#endif

#endif /* CSF_STATE_MACHINE_H */
