#include <string.h>

#include "csf/csf_log.h"
#include "csf/csf_string.h"
#include "csf_test.h"

typedef struct {
    int calls;
    csf_log_level_t level;
    char message[CSF_LOG_MAX_MESSAGE];
} capture_t;

static capture_t s_capture;

static void capture_sink(csf_log_level_t level, const char *message, void *ctx)
{
    capture_t *capture = ctx;
    capture->calls++;
    capture->level = level;
    (void)csf_str_copy(capture->message, sizeof(capture->message), message);
}

static void start_capture(void)
{
    memset(&s_capture, 0, sizeof(s_capture));
    csf_log_set_sink(capture_sink, &s_capture);
}

CSF_TEST(formats_and_passes_to_sink)
{
    start_capture();
    csf_log(CSF_LOG_WARN, "code %d: %s", 7, "low voltage");
    ASSERT_INT_EQ(1, s_capture.calls);
    ASSERT_INT_EQ(CSF_LOG_WARN, s_capture.level);
    ASSERT_STR_EQ("code 7: low voltage", s_capture.message);
}

CSF_TEST(level_filters_messages)
{
    start_capture();
    csf_log_set_level(CSF_LOG_ERROR);
    csf_log(CSF_LOG_WARN, "dropped");
    csf_log(CSF_LOG_ERROR, "kept");
    csf_log_set_level(CSF_LOG_INFO);
    ASSERT_INT_EQ(1, s_capture.calls);
    ASSERT_STR_EQ("kept", s_capture.message);
}

CSF_TEST(long_messages_are_truncated)
{
    char text[CSF_LOG_MAX_MESSAGE * 2];
    memset(text, 'a', sizeof(text) - 1);
    text[sizeof(text) - 1] = '\0';
    start_capture();
    csf_log(CSF_LOG_INFO, "%s", text);
    ASSERT_INT_EQ(CSF_LOG_MAX_MESSAGE - 1, strlen(s_capture.message));
}

CSF_TEST(null_sink_restores_default)
{
    start_capture();
    csf_log_set_sink(NULL, NULL);
    csf_log(CSF_LOG_INFO, "expected on stderr");
    ASSERT_INT_EQ(0, s_capture.calls);
}

CSF_TEST(level_names)
{
    ASSERT_STR_EQ("DEBUG", csf_log_level_str(CSF_LOG_DEBUG));
    ASSERT_STR_EQ("INFO", csf_log_level_str(CSF_LOG_INFO));
    ASSERT_STR_EQ("WARN", csf_log_level_str(CSF_LOG_WARN));
    ASSERT_STR_EQ("ERROR", csf_log_level_str(CSF_LOG_ERROR));
    ASSERT_STR_EQ("?", csf_log_level_str((csf_log_level_t)99));
}

int main(void)
{
    CSF_RUN(formats_and_passes_to_sink);
    CSF_RUN(level_filters_messages);
    CSF_RUN(long_messages_are_truncated);
    CSF_RUN(null_sink_restores_default);
    CSF_RUN(level_names);
    return csf_test_summary();
}
