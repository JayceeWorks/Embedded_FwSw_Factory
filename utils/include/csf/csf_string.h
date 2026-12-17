/* Bounds-checked string helpers. */
#ifndef CSF_STRING_H
#define CSF_STRING_H

#include <stddef.h>

#include "csf/csf_status.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Always NUL-terminates dst. Returns CSF_ERR_RANGE if src had to be truncated. */
csf_status_t csf_str_copy(char *dst, size_t dst_size, const char *src);
/* Reverses the bytes in place. */
csf_status_t csf_str_reverse(char *str);
/* Removes leading and trailing whitespace in place. */
csf_status_t csf_str_trim(char *str);
/* Parses a whole base-10 integer. Empty input, trailing characters and overflow return
 * CSF_ERR_RANGE and leave *out unchanged. */
csf_status_t csf_str_to_int(const char *str, int *out);

#ifdef __cplusplus
}
#endif

#endif /* CSF_STRING_H */
