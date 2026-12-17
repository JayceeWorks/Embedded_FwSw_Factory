/* Command (behavioural): represent an operation as data so it can be undone and redone. */
#ifndef CSF_COMMAND_H
#define CSF_COMMAND_H

#include <stddef.h>

#include "csf/csf_status.h"
#include "csf/csf_vector.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    csf_status_t (*execute)(void *receiver, int arg);
    csf_status_t (*undo)(void *receiver, int arg);
    void *receiver;
    int arg;
} csf_command_t;

typedef struct {
    csf_vector_t commands; /* csf_command_t */
    size_t done;           /* commands[0..done) are executed, the rest can be redone */
} csf_command_history_t;

csf_status_t csf_command_history_init(csf_command_history_t *history);
void csf_command_history_free(csf_command_history_t *history);
/* Executes the command and records it if it succeeds. This discards the redo list. */
csf_status_t csf_command_execute(csf_command_history_t *history, const csf_command_t *command);
/* Both return CSF_ERR_EMPTY when there is nothing to undo or redo. */
csf_status_t csf_command_undo(csf_command_history_t *history);
csf_status_t csf_command_redo(csf_command_history_t *history);

#ifdef __cplusplus
}
#endif

#endif /* CSF_COMMAND_H */
