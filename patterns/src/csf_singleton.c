#include "csf/csf_singleton.h"

#include <stdbool.h>
#include <string.h>

#include "csf/csf_string.h"

struct csf_config {
    char name[CSF_CONFIG_NAME_SIZE];
    int verbosity;
};

static csf_config_t s_instance;
static bool s_initialised;

csf_config_t *csf_config_instance(void)
{
    if (!s_initialised) {
        csf_config_reset();
    }
    return &s_instance;
}

csf_status_t csf_config_set_name(csf_config_t *config, const char *name)
{
    if (config == NULL || name == NULL) {
        return CSF_ERR_NULL;
    }
    if (strlen(name) >= sizeof(config->name)) {
        return CSF_ERR_RANGE;
    }
    return csf_str_copy(config->name, sizeof(config->name), name);
}

const char *csf_config_name(const csf_config_t *config)
{
    return config->name;
}

void csf_config_set_verbosity(csf_config_t *config, int verbosity)
{
    config->verbosity = verbosity;
}

int csf_config_verbosity(const csf_config_t *config)
{
    return config->verbosity;
}

void csf_config_reset(void)
{
    (void)csf_str_copy(s_instance.name, sizeof(s_instance.name), "default");
    s_instance.verbosity = 1;
    s_initialised = true;
}
