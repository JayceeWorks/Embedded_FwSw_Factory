/* Levelled logger with a replaceable output sink. Process-wide, not synchronised. */
#ifndef CSF_LOG_H
#define CSF_LOG_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { CSF_LOG_DEBUG, CSF_LOG_INFO, CSF_LOG_WARN, CSF_LOG_ERROR } csf_log_level_t;

/* Longer messages are truncated. */
#define CSF_LOG_MAX_MESSAGE 256

typedef void (*csf_log_sink_fn)(csf_log_level_t level, const char *message, void *ctx);

#if defined(__GNUC__) || defined(__clang__)
#define CSF_PRINTF_FORMAT(fmt, args) __attribute__((format(printf, fmt, args)))
#else
#define CSF_PRINTF_FORMAT(fmt, args)
#endif

/* Messages below this level are dropped. Default: CSF_LOG_INFO. */
void csf_log_set_level(csf_log_level_t level);
/* NULL restores the default sink, which writes to stderr. */
void csf_log_set_sink(csf_log_sink_fn sink, void *ctx);
void csf_log(csf_log_level_t level, const char *fmt, ...) CSF_PRINTF_FORMAT(2, 3);
const char *csf_log_level_str(csf_log_level_t level);

#ifdef __cplusplus
}
#endif

#endif /* CSF_LOG_H */
