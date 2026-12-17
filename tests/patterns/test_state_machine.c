#include "csf/csf_state_machine.h"
#include "csf_test.h"

enum { LOCKED, UNLOCKED };
enum { EV_COIN, EV_PUSH };

typedef struct {
    int coins;
    bool accepts_coins;
} turnstile_t;

static bool coin_accepted(void *ctx)
{
    return ((const turnstile_t *)ctx)->accepts_coins;
}

static void count_coin(void *ctx)
{
    ((turnstile_t *)ctx)->coins++;
}

static const csf_transition_t TURNSTILE[] = {
    {LOCKED, EV_COIN, UNLOCKED, coin_accepted, count_coin},
    {UNLOCKED, EV_PUSH, LOCKED, NULL, NULL},
};
#define TURNSTILE_LEN (sizeof(TURNSTILE) / sizeof(TURNSTILE[0]))

CSF_TEST(follows_the_table_and_runs_actions)
{
    turnstile_t turnstile = {0, true};
    csf_state_machine_t machine;
    ASSERT_INT_EQ(CSF_OK,
                  csf_state_machine_init(&machine, TURNSTILE, TURNSTILE_LEN, LOCKED, &turnstile));
    ASSERT_INT_EQ(CSF_OK, csf_state_machine_dispatch(&machine, EV_COIN));
    ASSERT_INT_EQ(UNLOCKED, machine.state);
    ASSERT_INT_EQ(1, turnstile.coins);
    ASSERT_INT_EQ(CSF_OK, csf_state_machine_dispatch(&machine, EV_PUSH));
    ASSERT_INT_EQ(LOCKED, machine.state);
}

CSF_TEST(guard_blocks_the_transition)
{
    turnstile_t turnstile = {0, false};
    csf_state_machine_t machine;
    (void)csf_state_machine_init(&machine, TURNSTILE, TURNSTILE_LEN, LOCKED, &turnstile);
    ASSERT_INT_EQ(CSF_ERR_REJECTED, csf_state_machine_dispatch(&machine, EV_COIN));
    ASSERT_INT_EQ(LOCKED, machine.state);
    ASSERT_INT_EQ(0, turnstile.coins);
}

CSF_TEST(unknown_event_leaves_state_unchanged)
{
    turnstile_t turnstile = {0, true};
    csf_state_machine_t machine;
    (void)csf_state_machine_init(&machine, TURNSTILE, TURNSTILE_LEN, LOCKED, &turnstile);
    ASSERT_INT_EQ(CSF_ERR_NOT_FOUND, csf_state_machine_dispatch(&machine, EV_PUSH));
    ASSERT_INT_EQ(LOCKED, machine.state);
}

int main(void)
{
    CSF_RUN(follows_the_table_and_runs_actions);
    CSF_RUN(guard_blocks_the_transition);
    CSF_RUN(unknown_event_leaves_state_unchanged);
    return csf_test_summary();
}
