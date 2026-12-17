#include "csf/csf_decorator.h"

#include <string.h>

#define UPPER_CHUNK 32

csf_status_t csf_writer_write(csf_writer_t *writer, const char *data, size_t len)
{
    if (writer == NULL || data == NULL) {
        return CSF_ERR_NULL;
    }
    return writer->write(writer, data, len);
}

static csf_status_t buffer_write(csf_writer_t *self, const char *data, size_t len)
{
    csf_buffer_writer_t *writer = (csf_buffer_writer_t *)self;
    if (len >= writer->size - writer->len) {
        return CSF_ERR_FULL;
    }
    memcpy(writer->buffer + writer->len, data, len);
    writer->len += len;
    writer->buffer[writer->len] = '\0';
    return CSF_OK;
}

csf_writer_t *csf_buffer_writer_init(csf_buffer_writer_t *writer, char *buffer, size_t size)
{
    writer->base.write = buffer_write;
    writer->buffer = buffer;
    writer->size = size;
    writer->len = 0;
    buffer[0] = '\0';
    return &writer->base;
}

/* Forwards in chunks, so a full inner writer may have accepted part of the data. */
static csf_status_t upper_write(csf_writer_t *self, const char *data, size_t len)
{
    csf_upper_writer_t *writer = (csf_upper_writer_t *)self;
    char chunk[UPPER_CHUNK];
    while (len > 0) {
        size_t n = (len < sizeof(chunk)) ? len : sizeof(chunk);
        for (size_t i = 0; i < n; i++) {
            char c = data[i];
            if (c >= 'a' && c <= 'z') {
                c = (char)(c - 'a' + 'A');
            }
            chunk[i] = c;
        }
        csf_status_t status = csf_writer_write(writer->inner, chunk, n);
        if (status != CSF_OK) {
            return status;
        }
        data += n;
        len -= n;
    }
    return CSF_OK;
}

csf_writer_t *csf_upper_writer_init(csf_upper_writer_t *writer, csf_writer_t *inner)
{
    writer->base.write = upper_write;
    writer->inner = inner;
    return &writer->base;
}

static csf_status_t counting_write(csf_writer_t *self, const char *data, size_t len)
{
    csf_counting_writer_t *writer = (csf_counting_writer_t *)self;
    csf_status_t status = csf_writer_write(writer->inner, data, len);
    if (status == CSF_OK) {
        writer->bytes += len;
    }
    return status;
}

csf_writer_t *csf_counting_writer_init(csf_counting_writer_t *writer, csf_writer_t *inner)
{
    writer->base.write = counting_write;
    writer->inner = inner;
    writer->bytes = 0;
    return &writer->base;
}
