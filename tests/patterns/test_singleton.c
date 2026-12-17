#include "csf/csf_singleton.h"
#include "csf_test.h"

/* Must run first: csf_config_reset would hide a missing lazy initialisation. */
CSF_TEST(first_access_initialises_defaults)
{
    ASSERT_STR_EQ("default", csf_config_name(csf_config_instance()));
}

CSF_TEST(instance_is_shared)
{
    csf_config_reset();
    csf_config_set_verbosity(csf_config_instance(), 3);
    ASSERT_INT_EQ(3, csf_config_verbosity(csf_config_instance()));
}

CSF_TEST(reset_restores_defaults)
{
    ASSERT_INT_EQ(CSF_OK, csf_config_set_name(csf_config_instance(), "motor"));
    ASSERT_STR_EQ("motor", csf_config_name(csf_config_instance()));
    csf_config_reset();
    ASSERT_STR_EQ("default", csf_config_name(csf_config_instance()));
    ASSERT_INT_EQ(1, csf_config_verbosity(csf_config_instance()));
}

CSF_TEST(name_that_does_not_fit_is_rejected)
{
    const char *too_long = "0123456789012345678901234567890123456789";
    csf_config_reset();
    ASSERT_INT_EQ(CSF_ERR_RANGE, csf_config_set_name(csf_config_instance(), too_long));
    ASSERT_STR_EQ("default", csf_config_name(csf_config_instance()));
}

int main(void)
{
    CSF_RUN(first_access_initialises_defaults);
    CSF_RUN(instance_is_shared);
    CSF_RUN(reset_restores_defaults);
    CSF_RUN(name_that_does_not_fit_is_rejected);
    return csf_test_summary();
}
