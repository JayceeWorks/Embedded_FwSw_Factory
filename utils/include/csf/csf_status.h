/* Status codes returned by every fallible csf function. */
#ifndef CSF_STATUS_H
#define CSF_STATUS_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    CSF_OK = 0,
    CSF_ERR_NULL,      /* a required pointer was NULL */
    CSF_ERR_NOMEM,     /* allocation failed */
    CSF_ERR_FULL,      /* fixed capacity exhausted */
    CSF_ERR_EMPTY,     /* nothing to return */
    CSF_ERR_RANGE,     /* argument, index or size out of range */
    CSF_ERR_NOT_FOUND, /* no such key, name or transition */
    CSF_ERR_EXISTS,    /* key or name already present */
    CSF_ERR_REJECTED   /* refused by a guard or callback */
} csf_status_t;

const char *csf_status_str(csf_status_t status);

#ifdef __cplusplus
}
#endif

#endif /* CSF_STATUS_H */
