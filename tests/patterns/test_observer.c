#include "csf/csf_observer.h"
#include "csf_test.h"

typedef struct {
    int calls;
    int last_event;
    int last_value;
} listener_t;

static void on_event(void *ctx, int event, const void *data)
{
    listener_t *listener = ctx;
    listener->calls++;
    listener->last_event = event;
    listener->last_value = *(const int *)data;
}

CSF_TEST(all_attached_observers_are_notified)
{
    csf_subject_t subject;
    listener_t a = {0};
    listener_t b = {0};
    const int value = 42;
    csf_subject_init(&subject);
    ASSERT_INT_EQ(CSF_OK, csf_subject_attach(&subject, on_event, &a));
    ASSERT_INT_EQ(CSF_OK, csf_subject_attach(&subject, on_event, &b));
    ASSERT_INT_EQ(2, csf_subject_notify(&subject, 7, &value));
    ASSERT_INT_EQ(7, a.last_event);
    ASSERT_INT_EQ(42, b.last_value);
    ASSERT_INT_EQ(CSF_OK, csf_subject_detach(&subject, on_event, &a));
    ASSERT_INT_EQ(1, csf_subject_notify(&subject, 8, &value));
    ASSERT_INT_EQ(1, a.calls);
    ASSERT_INT_EQ(2, b.calls);
}

CSF_TEST(duplicates_and_overflow_are_rejected)
{
    csf_subject_t subject;
    listener_t listeners[CSF_SUBJECT_MAX_OBSERVERS + 1];
    csf_subject_init(&subject);
    for (int i = 0; i < CSF_SUBJECT_MAX_OBSERVERS; i++) {
        ASSERT_INT_EQ(CSF_OK, csf_subject_attach(&subject, on_event, &listeners[i]));
    }
    ASSERT_INT_EQ(CSF_ERR_EXISTS, csf_subject_attach(&subject, on_event, &listeners[0]));
    listener_t *extra = &listeners[CSF_SUBJECT_MAX_OBSERVERS];
    ASSERT_INT_EQ(CSF_ERR_FULL, csf_subject_attach(&subject, on_event, extra));
    ASSERT_INT_EQ(CSF_ERR_NOT_FOUND, csf_subject_detach(&subject, on_event, extra));
}

static csf_subject_t s_subject;
static int s_once_calls;

static void on_event_once(void *ctx, int event, const void *data)
{
    (void)event;
    (void)data;
    s_once_calls++;
    (void)csf_subject_detach(&s_subject, on_event_once, ctx);
}

CSF_TEST(observer_may_detach_itself)
{
    csf_subject_init(&s_subject);
    (void)csf_subject_attach(&s_subject, on_event_once, NULL);
    ASSERT_INT_EQ(1, csf_subject_notify(&s_subject, 0, NULL));
    ASSERT_INT_EQ(0, csf_subject_notify(&s_subject, 0, NULL));
    ASSERT_INT_EQ(1, s_once_calls);
}

int main(void)
{
    CSF_RUN(all_attached_observers_are_notified);
    CSF_RUN(duplicates_and_overflow_are_rejected);
    CSF_RUN(observer_may_detach_itself);
    return csf_test_summary();
}
