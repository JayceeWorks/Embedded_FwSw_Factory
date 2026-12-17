#include "csf/csf_log.h"

#include <stdarg.h>
#include <stdio.h>

static void stderr_sink(csf_log_level_t level, const char *message, void *ctx)
{
    (void)ctx;
    fprintf(stderr, "[%s] %s\n", csf_log_level_str(level), message);
}

static csf_log_level_t s_level = CSF_LOG_INFO;
static csf_log_sink_fn s_sink = stderr_sink;
static void *s_sink_ctx;

void csf_log_set_level(csf_log_level_t level)
{
    s_level = level;
}

void csf_log_set_sink(csf_log_sink_fn sink, void *ctx)
{
    s_sink = (sink != NULL) ? sink : stderr_sink;
    s_sink_ctx = ctx;
}

void csf_log(csf_log_level_t level, const char *fmt, ...)
{
    if (level < s_level || fmt == NULL) {
        return;
    }
    char message[CSF_LOG_MAX_MESSAGE];
    va_list args;
    va_start(args, fmt);
    (void)vsnprintf(message, sizeof(message), fmt, args);
    va_end(args);
    message[sizeof(message) - 1] = '\0'; /* old msvcrt versions may not terminate */
    s_sink(level, message, s_sink_ctx);
}

const char *csf_log_level_str(csf_log_level_t level)
{
    switch (level) {
    case CSF_LOG_DEBUG:
        return "DEBUG";
    case CSF_LOG_INFO:
        return "INFO";
    case CSF_LOG_WARN:
        return "WARN";
    case CSF_LOG_ERROR:
        return "ERROR";
    }
    return "?";
}
