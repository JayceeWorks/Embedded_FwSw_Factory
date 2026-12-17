#include "csf/csf_observer.h"

#include <string.h>

static csf_observer_t *find(csf_subject_t *subject, csf_observer_fn notify, const void *ctx)
{
    for (size_t i = 0; i < CSF_SUBJECT_MAX_OBSERVERS; i++) {
        csf_observer_t *observer = &subject->observers[i];
        if (observer->notify == notify && observer->ctx == ctx) {
            return observer;
        }
    }
    return NULL;
}

void csf_subject_init(csf_subject_t *subject)
{
    memset(subject, 0, sizeof(*subject));
}

csf_status_t csf_subject_attach(csf_subject_t *subject, csf_observer_fn notify, void *ctx)
{
    if (subject == NULL || notify == NULL) {
        return CSF_ERR_NULL;
    }
    if (find(subject, notify, ctx) != NULL) {
        return CSF_ERR_EXISTS;
    }
    csf_observer_t *slot = find(subject, NULL, NULL);
    if (slot == NULL) {
        return CSF_ERR_FULL;
    }
    slot->notify = notify;
    slot->ctx = ctx;
    return CSF_OK;
}

csf_status_t csf_subject_detach(csf_subject_t *subject, csf_observer_fn notify, void *ctx)
{
    if (subject == NULL || notify == NULL) {
        return CSF_ERR_NULL;
    }
    csf_observer_t *observer = find(subject, notify, ctx);
    if (observer == NULL) {
        return CSF_ERR_NOT_FOUND;
    }
    observer->notify = NULL;
    observer->ctx = NULL;
    return CSF_OK;
}

size_t csf_subject_notify(const csf_subject_t *subject, int event, const void *data)
{
    size_t called = 0;
    if (subject == NULL) {
        return 0;
    }
    for (size_t i = 0; i < CSF_SUBJECT_MAX_OBSERVERS; i++) {
        csf_observer_t observer = subject->observers[i];
        if (observer.notify != NULL) {
            observer.notify(observer.ctx, event, data);
            called++;
        }
    }
    return called;
}
