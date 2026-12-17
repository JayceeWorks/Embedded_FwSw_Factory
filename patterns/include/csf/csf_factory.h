/* Factory (creational): create objects by name, so callers do not depend on concrete types. */
#ifndef CSF_FACTORY_H
#define CSF_FACTORY_H

#include <stddef.h>

#include "csf/csf_status.h"

#ifdef __cplusplus
extern "C" {
#endif

#define CSF_FACTORY_MAX_PRODUCTS 16

/* Returns the new object, or NULL on failure. arg is passed through from csf_factory_create. */
typedef void *(*csf_factory_create_fn)(const void *arg);
typedef void (*csf_factory_destroy_fn)(void *object);

typedef struct {
    const char *name; /* not copied: must outlive the factory */
    csf_factory_create_fn create;
    csf_factory_destroy_fn destroy;
} csf_factory_product_t;

typedef struct {
    csf_factory_product_t products[CSF_FACTORY_MAX_PRODUCTS];
    size_t count;
} csf_factory_t;

void csf_factory_init(csf_factory_t *factory);
csf_status_t csf_factory_register(csf_factory_t *factory, const csf_factory_product_t *product);
csf_status_t csf_factory_create(const csf_factory_t *factory, const char *name, const void *arg,
                                void **out);
/* name must be the one the object was created with. */
csf_status_t csf_factory_destroy(const csf_factory_t *factory, const char *name, void *object);

#ifdef __cplusplus
}
#endif

#endif /* CSF_FACTORY_H */
