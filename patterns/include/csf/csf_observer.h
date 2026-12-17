/* Observer (behavioural): a subject notifies any number of registered callbacks. */
#ifndef CSF_OBSERVER_H
#define CSF_OBSERVER_H

#include <stddef.h>

#include "csf/csf_status.h"

#ifdef __cplusplus
extern "C" {
#endif

#define CSF_SUBJECT_MAX_OBSERVERS 8

typedef void (*csf_observer_fn)(void *ctx, int event, const void *data);

typedef struct {
    csf_observer_fn notify; /* NULL marks a free slot */
    void *ctx;
} csf_observer_t;

typedef struct {
    csf_observer_t observers[CSF_SUBJECT_MAX_OBSERVERS];
} csf_subject_t;

void csf_subject_init(csf_subject_t *subject);
/* An observer is identified by the pair (notify, ctx). */
csf_status_t csf_subject_attach(csf_subject_t *subject, csf_observer_fn notify, void *ctx);
/* May be called from inside a callback. */
csf_status_t csf_subject_detach(csf_subject_t *subject, csf_observer_fn notify, void *ctx);
/* Calls every observer, in no guaranteed order. Returns how many were called. */
size_t csf_subject_notify(const csf_subject_t *subject, int event, const void *data);

#ifdef __cplusplus
}
#endif

#endif /* CSF_OBSERVER_H */
