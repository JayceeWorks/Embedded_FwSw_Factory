#include "csf/csf_factory.h"

#include <string.h>

static const csf_factory_product_t *find(const csf_factory_t *factory, const char *name)
{
    for (size_t i = 0; i < factory->count; i++) {
        if (strcmp(factory->products[i].name, name) == 0) {
            return &factory->products[i];
        }
    }
    return NULL;
}

void csf_factory_init(csf_factory_t *factory)
{
    memset(factory, 0, sizeof(*factory));
}

csf_status_t csf_factory_register(csf_factory_t *factory, const csf_factory_product_t *product)
{
    if (factory == NULL || product == NULL || product->name == NULL || product->create == NULL ||
        product->destroy == NULL) {
        return CSF_ERR_NULL;
    }
    if (find(factory, product->name) != NULL) {
        return CSF_ERR_EXISTS;
    }
    if (factory->count == CSF_FACTORY_MAX_PRODUCTS) {
        return CSF_ERR_FULL;
    }
    factory->products[factory->count++] = *product;
    return CSF_OK;
}

csf_status_t csf_factory_create(const csf_factory_t *factory, const char *name, const void *arg,
                                void **out)
{
    if (factory == NULL || name == NULL || out == NULL) {
        return CSF_ERR_NULL;
    }
    const csf_factory_product_t *product = find(factory, name);
    if (product == NULL) {
        return CSF_ERR_NOT_FOUND;
    }
    void *object = product->create(arg);
    if (object == NULL) {
        return CSF_ERR_NOMEM;
    }
    *out = object;
    return CSF_OK;
}

csf_status_t csf_factory_destroy(const csf_factory_t *factory, const char *name, void *object)
{
    if (factory == NULL || name == NULL || object == NULL) {
        return CSF_ERR_NULL;
    }
    const csf_factory_product_t *product = find(factory, name);
    if (product == NULL) {
        return CSF_ERR_NOT_FOUND;
    }
    product->destroy(object);
    return CSF_OK;
}
