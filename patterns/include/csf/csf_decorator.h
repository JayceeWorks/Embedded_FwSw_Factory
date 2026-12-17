/* Decorator (structural): add behaviour to a writer by wrapping it in another writer.
 * Wrappers have the same interface as what they wrap, so they can be stacked in any order. */
#ifndef CSF_DECORATOR_H
#define CSF_DECORATOR_H

#include <stddef.h>

#include "csf/csf_status.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct csf_writer {
    csf_status_t (*write)(struct csf_writer *self, const char *data, size_t len);
} csf_writer_t;

csf_status_t csf_writer_write(csf_writer_t *writer, const char *data, size_t len);

/* Concrete component: writes to a buffer that is always NUL-terminated. */
typedef struct {
    csf_writer_t base; /* must be first */
    char *buffer;
    size_t size;
    size_t len;
} csf_buffer_writer_t;

/* size includes the terminator and must be at least 1. */
csf_writer_t *csf_buffer_writer_init(csf_buffer_writer_t *writer, char *buffer, size_t size);

/* Decorator: converts ASCII letters to upper case. */
typedef struct {
    csf_writer_t base; /* must be first */
    csf_writer_t *inner;
} csf_upper_writer_t;

csf_writer_t *csf_upper_writer_init(csf_upper_writer_t *writer, csf_writer_t *inner);

/* Decorator: counts the bytes that the inner writer accepted. */
typedef struct {
    csf_writer_t base; /* must be first */
    csf_writer_t *inner;
    size_t bytes;
} csf_counting_writer_t;

csf_writer_t *csf_counting_writer_init(csf_counting_writer_t *writer, csf_writer_t *inner);

#ifdef __cplusplus
}
#endif

#endif /* CSF_DECORATOR_H */
