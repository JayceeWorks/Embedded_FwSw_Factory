#include "csf/csf_hashmap.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_BUCKETS 16u

struct csf_hashmap_entry {
    csf_hashmap_entry_t *next;
    char *key;
    void *value;
    uint32_t hash;
};

/* FNV-1a */
static uint32_t hash_key(const char *key)
{
    uint32_t hash = 2166136261u;
    for (; *key != '\0'; key++) {
        hash ^= (unsigned char)*key;
        hash *= 16777619u;
    }
    return hash;
}

/* Returns the link that points at the entry, or the NULL link ending its bucket. */
static csf_hashmap_entry_t **find_link(const csf_hashmap_t *map, const char *key, uint32_t hash)
{
    csf_hashmap_entry_t **link = &map->buckets[hash % map->bucket_count];
    while (*link != NULL && ((*link)->hash != hash || strcmp((*link)->key, key) != 0)) {
        link = &(*link)->next;
    }
    return link;
}

static csf_status_t grow(csf_hashmap_t *map)
{
    size_t count = map->bucket_count * 2;
    csf_hashmap_entry_t **buckets = calloc(count, sizeof(csf_hashmap_entry_t *));
    if (buckets == NULL) {
        return CSF_ERR_NOMEM;
    }
    for (size_t i = 0; i < map->bucket_count; i++) {
        csf_hashmap_entry_t *entry = map->buckets[i];
        while (entry != NULL) {
            csf_hashmap_entry_t *next = entry->next;
            size_t index = entry->hash % count;
            entry->next = buckets[index];
            buckets[index] = entry;
            entry = next;
        }
    }
    free(map->buckets);
    map->buckets = buckets;
    map->bucket_count = count;
    return CSF_OK;
}

csf_status_t csf_hashmap_init(csf_hashmap_t *map)
{
    if (map == NULL) {
        return CSF_ERR_NULL;
    }
    map->size = 0;
    map->bucket_count = INITIAL_BUCKETS;
    map->buckets = calloc(INITIAL_BUCKETS, sizeof(csf_hashmap_entry_t *));
    return (map->buckets == NULL) ? CSF_ERR_NOMEM : CSF_OK;
}

void csf_hashmap_free(csf_hashmap_t *map)
{
    if (map == NULL || map->buckets == NULL) {
        return;
    }
    for (size_t i = 0; i < map->bucket_count; i++) {
        csf_hashmap_entry_t *entry = map->buckets[i];
        while (entry != NULL) {
            csf_hashmap_entry_t *next = entry->next;
            free(entry->key);
            free(entry);
            entry = next;
        }
    }
    free(map->buckets);
    map->buckets = NULL;
    map->bucket_count = 0;
    map->size = 0;
}

csf_status_t csf_hashmap_put(csf_hashmap_t *map, const char *key, void *value)
{
    if (map == NULL || map->buckets == NULL || key == NULL) {
        return CSF_ERR_NULL;
    }
    uint32_t hash = hash_key(key);
    csf_hashmap_entry_t *existing = *find_link(map, key, hash);
    if (existing != NULL) {
        existing->value = value;
        return CSF_OK;
    }
    /* Grow at 75% load. */
    if (map->size >= map->bucket_count - (map->bucket_count / 4)) {
        csf_status_t status = grow(map);
        if (status != CSF_OK) {
            return status;
        }
    }
    size_t key_size = strlen(key) + 1;
    csf_hashmap_entry_t *entry = malloc(sizeof(*entry));
    char *key_copy = malloc(key_size);
    if (entry == NULL || key_copy == NULL) {
        free(entry);
        free(key_copy);
        return CSF_ERR_NOMEM;
    }
    memcpy(key_copy, key, key_size);
    size_t index = hash % map->bucket_count;
    entry->key = key_copy;
    entry->value = value;
    entry->hash = hash;
    entry->next = map->buckets[index];
    map->buckets[index] = entry;
    map->size++;
    return CSF_OK;
}

csf_status_t csf_hashmap_get(const csf_hashmap_t *map, const char *key, void **out)
{
    if (map == NULL || map->buckets == NULL || key == NULL || out == NULL) {
        return CSF_ERR_NULL;
    }
    const csf_hashmap_entry_t *entry = *find_link(map, key, hash_key(key));
    if (entry == NULL) {
        return CSF_ERR_NOT_FOUND;
    }
    *out = entry->value;
    return CSF_OK;
}

bool csf_hashmap_contains(const csf_hashmap_t *map, const char *key)
{
    void *ignored = NULL;
    return csf_hashmap_get(map, key, &ignored) == CSF_OK;
}

csf_status_t csf_hashmap_remove(csf_hashmap_t *map, const char *key)
{
    if (map == NULL || map->buckets == NULL || key == NULL) {
        return CSF_ERR_NULL;
    }
    csf_hashmap_entry_t **link = find_link(map, key, hash_key(key));
    csf_hashmap_entry_t *entry = *link;
    if (entry == NULL) {
        return CSF_ERR_NOT_FOUND;
    }
    *link = entry->next;
    free(entry->key);
    free(entry);
    map->size--;
    return CSF_OK;
}
