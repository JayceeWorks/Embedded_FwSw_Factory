#include <string.h>

#include "csf/csf_status.h"
#include "csf_test.h"

CSF_TEST(every_status_has_text)
{
    for (int i = CSF_OK; i <= CSF_ERR_REJECTED; i++) {
        ASSERT_TRUE(strcmp("unknown", csf_status_str((csf_status_t)i)) != 0);
    }
    ASSERT_STR_EQ("ok", csf_status_str(CSF_OK));
}

CSF_TEST(invalid_status_is_unknown)
{
    ASSERT_STR_EQ("unknown", csf_status_str((csf_status_t)99));
}

int main(void)
{
    CSF_RUN(every_status_has_text);
    CSF_RUN(invalid_status_is_unknown);
    return csf_test_summary();
}
