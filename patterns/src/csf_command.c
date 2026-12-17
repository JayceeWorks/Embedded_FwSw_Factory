#include "csf/csf_command.h"

csf_status_t csf_command_history_init(csf_command_history_t *history)
{
    if (history == NULL) {
        return CSF_ERR_NULL;
    }
    history->done = 0;
    return csf_vector_init(&history->commands, sizeof(csf_command_t));
}

void csf_command_history_free(csf_command_history_t *history)
{
    if (history != NULL) {
        csf_vector_free(&history->commands);
        history->done = 0;
    }
}

csf_status_t csf_command_execute(csf_command_history_t *history, const csf_command_t *command)
{
    if (history == NULL || command == NULL || command->execute == NULL || command->undo == NULL) {
        return CSF_ERR_NULL;
    }
    /* Grow the history first: an executed command that cannot be recorded cannot be undone. */
    if (history->done == history->commands.capacity) {
        csf_status_t grown = csf_vector_reserve(&history->commands, (history->done * 2) + 8);
        if (grown != CSF_OK) {
            return grown;
        }
    }
    csf_status_t status = command->execute(command->receiver, command->arg);
    if (status != CSF_OK) {
        return status;
    }
    while (history->commands.size > history->done) {
        (void)csf_vector_pop(&history->commands, NULL);
    }
    status = csf_vector_push(&history->commands, command);
    if (status == CSF_OK) {
        history->done++;
    }
    return status;
}

csf_status_t csf_command_undo(csf_command_history_t *history)
{
    if (history == NULL) {
        return CSF_ERR_NULL;
    }
    if (history->done == 0) {
        return CSF_ERR_EMPTY;
    }
    const csf_command_t *command = csf_vector_at(&history->commands, history->done - 1);
    csf_status_t status = command->undo(command->receiver, command->arg);
    if (status == CSF_OK) {
        history->done--;
    }
    return status;
}

csf_status_t csf_command_redo(csf_command_history_t *history)
{
    if (history == NULL) {
        return CSF_ERR_NULL;
    }
    const csf_command_t *command = csf_vector_at(&history->commands, history->done);
    if (command == NULL) {
        return CSF_ERR_EMPTY;
    }
    csf_status_t status = command->execute(command->receiver, command->arg);
    if (status == CSF_OK) {
        history->done++;
    }
    return status;
}
