/* Hash map from string keys (copied) to void pointers (owned by the caller). */
#ifndef CSF_HASHMAP_H
#define CSF_HASHMAP_H

#include <stdbool.h>
#include <stddef.h>

#include "csf/csf_status.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct csf_hashmap_entry csf_hashmap_entry_t;

typedef struct {
    csf_hashmap_entry_t **buckets;
    size_t bucket_count;
    size_t size;
} csf_hashmap_t;

csf_status_t csf_hashmap_init(csf_hashmap_t *map);
/* Frees the map and its key copies, not the values. */
void csf_hashmap_free(csf_hashmap_t *map);
/* Inserts the key, or replaces its value if it is already present. */
csf_status_t csf_hashmap_put(csf_hashmap_t *map, const char *key, void *value);
csf_status_t csf_hashmap_get(const csf_hashmap_t *map, const char *key, void **out);
bool csf_hashmap_contains(const csf_hashmap_t *map, const char *key);
csf_status_t csf_hashmap_remove(csf_hashmap_t *map, const char *key);

#ifdef __cplusplus
}
#endif

#endif /* CSF_HASHMAP_H */
