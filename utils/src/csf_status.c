#include "csf/csf_status.h"

const char *csf_status_str(csf_status_t status)
{
    switch (status) {
    case CSF_OK:
        return "ok";
    case CSF_ERR_NULL:
        return "null pointer";
    case CSF_ERR_NOMEM:
        return "out of memory";
    case CSF_ERR_FULL:
        return "full";
    case CSF_ERR_EMPTY:
        return "empty";
    case CSF_ERR_RANGE:
        return "out of range";
    case CSF_ERR_NOT_FOUND:
        return "not found";
    case CSF_ERR_EXISTS:
        return "already exists";
    case CSF_ERR_REJECTED:
        return "rejected";
    }
    return "unknown";
}
