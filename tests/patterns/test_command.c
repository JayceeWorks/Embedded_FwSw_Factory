#include "csf/csf_command.h"
#include "csf_test.h"

static csf_status_t add(void *receiver, int arg)
{
    *(int *)receiver += arg;
    return CSF_OK;
}

static csf_status_t subtract(void *receiver, int arg)
{
    *(int *)receiver -= arg;
    return CSF_OK;
}

static csf_status_t refuse(void *receiver, int arg)
{
    (void)receiver;
    (void)arg;
    return CSF_ERR_REJECTED;
}

CSF_TEST(undo_and_redo)
{
    csf_command_history_t history;
    int total = 0;
    ASSERT_INT_EQ(CSF_OK, csf_command_history_init(&history));
    for (int i = 1; i <= 20; i++) {
        csf_command_t command = {add, subtract, &total, i};
        ASSERT_INT_EQ(CSF_OK, csf_command_execute(&history, &command));
    }
    ASSERT_INT_EQ(210, total);
    ASSERT_INT_EQ(CSF_OK, csf_command_undo(&history));
    ASSERT_INT_EQ(CSF_OK, csf_command_undo(&history));
    ASSERT_INT_EQ(171, total);
    ASSERT_INT_EQ(CSF_OK, csf_command_redo(&history));
    ASSERT_INT_EQ(190, total);
    csf_command_history_free(&history);
}

CSF_TEST(new_command_discards_redo)
{
    csf_command_history_t history;
    int total = 0;
    csf_command_t add_one = {add, subtract, &total, 1};
    csf_command_t add_ten = {add, subtract, &total, 10};
    (void)csf_command_history_init(&history);
    ASSERT_INT_EQ(CSF_ERR_EMPTY, csf_command_undo(&history));
    (void)csf_command_execute(&history, &add_one);
    (void)csf_command_undo(&history);
    (void)csf_command_execute(&history, &add_ten);
    ASSERT_INT_EQ(CSF_ERR_EMPTY, csf_command_redo(&history));
    ASSERT_INT_EQ(10, total);
    csf_command_history_free(&history);
}

CSF_TEST(failed_command_is_not_recorded)
{
    csf_command_history_t history;
    csf_command_t command = {refuse, refuse, NULL, 0};
    (void)csf_command_history_init(&history);
    ASSERT_INT_EQ(CSF_ERR_REJECTED, csf_command_execute(&history, &command));
    ASSERT_INT_EQ(CSF_ERR_EMPTY, csf_command_undo(&history));
    csf_command_history_free(&history);
}

int main(void)
{
    CSF_RUN(undo_and_redo);
    CSF_RUN(new_command_discards_redo);
    CSF_RUN(failed_command_is_not_recorded);
    return csf_test_summary();
}
