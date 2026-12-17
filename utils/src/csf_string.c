#include "csf/csf_string.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

csf_status_t csf_str_copy(char *dst, size_t dst_size, const char *src)
{
    if (dst == NULL || src == NULL) {
        return CSF_ERR_NULL;
    }
    if (dst_size == 0) {
        return CSF_ERR_RANGE;
    }
    size_t len = strlen(src);
    csf_status_t status = CSF_OK;
    if (len >= dst_size) {
        len = dst_size - 1;
        status = CSF_ERR_RANGE;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
    return status;
}

csf_status_t csf_str_reverse(char *str)
{
    if (str == NULL) {
        return CSF_ERR_NULL;
    }
    size_t len = strlen(str);
    for (size_t i = 0; i < len / 2; i++) {
        char tmp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = tmp;
    }
    return CSF_OK;
}

csf_status_t csf_str_trim(char *str)
{
    if (str == NULL) {
        return CSF_ERR_NULL;
    }
    const char *start = str;
    while (isspace((unsigned char)*start)) {
        start++;
    }
    size_t len = strlen(start);
    while (len > 0 && isspace((unsigned char)start[len - 1])) {
        len--;
    }
    memmove(str, start, len);
    str[len] = '\0';
    return CSF_OK;
}

csf_status_t csf_str_to_int(const char *str, int *out)
{
    if (str == NULL || out == NULL) {
        return CSF_ERR_NULL;
    }
    char *end = NULL;
    errno = 0;
    long value = strtol(str, &end, 10);
    if (end == str || *end != '\0' || errno == ERANGE) {
        return CSF_ERR_RANGE;
    }
#if LONG_MAX > INT_MAX
    if (value < INT_MIN || value > INT_MAX) {
        return CSF_ERR_RANGE;
    }
#endif
    *out = (int)value;
    return CSF_OK;
}
