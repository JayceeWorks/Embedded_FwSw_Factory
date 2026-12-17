/* Singleton (creational): one shared, lazily initialised application configuration.
 * The struct is opaque, so no second instance can be created outside the module.
 * Call csf_config_instance() once before starting threads: initialisation is not locked. */
#ifndef CSF_SINGLETON_H
#define CSF_SINGLETON_H

#include "csf/csf_status.h"

#ifdef __cplusplus
extern "C" {
#endif

#define CSF_CONFIG_NAME_SIZE 32

typedef struct csf_config csf_config_t;

csf_config_t *csf_config_instance(void);
/* Returns CSF_ERR_RANGE and keeps the old name if name does not fit. */
csf_status_t csf_config_set_name(csf_config_t *config, const char *name);
const char *csf_config_name(const csf_config_t *config);
void csf_config_set_verbosity(csf_config_t *config, int verbosity);
int csf_config_verbosity(const csf_config_t *config);
/* Restores the defaults, mainly so that tests stay independent of each other. */
void csf_config_reset(void);

#ifdef __cplusplus
}
#endif

#endif /* CSF_SINGLETON_H */
