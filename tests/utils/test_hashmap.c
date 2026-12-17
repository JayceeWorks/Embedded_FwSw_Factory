#include <stdio.h>

#include "csf/csf_hashmap.h"
#include "csf_test.h"

CSF_TEST(put_get_replace_remove)
{
    csf_hashmap_t map;
    int a = 1;
    int b = 2;
    void *out = NULL;
    ASSERT_INT_EQ(CSF_OK, csf_hashmap_init(&map));
    ASSERT_INT_EQ(CSF_OK, csf_hashmap_put(&map, "key", &a));
    ASSERT_INT_EQ(CSF_OK, csf_hashmap_get(&map, "key", &out));
    ASSERT_TRUE(out == &a);
    ASSERT_INT_EQ(CSF_OK, csf_hashmap_put(&map, "key", &b));
    ASSERT_INT_EQ(1, map.size);
    ASSERT_INT_EQ(CSF_OK, csf_hashmap_get(&map, "key", &out));
    ASSERT_TRUE(out == &b);
    ASSERT_INT_EQ(CSF_OK, csf_hashmap_remove(&map, "key"));
    ASSERT_FALSE(csf_hashmap_contains(&map, "key"));
    ASSERT_INT_EQ(CSF_ERR_NOT_FOUND, csf_hashmap_remove(&map, "key"));
    csf_hashmap_free(&map);
}

CSF_TEST(keys_are_copied)
{
    csf_hashmap_t map;
    char key[] = "abc";
    int value = 1;
    (void)csf_hashmap_init(&map);
    (void)csf_hashmap_put(&map, key, &value);
    key[0] = 'X';
    ASSERT_TRUE(csf_hashmap_contains(&map, "abc"));
    ASSERT_FALSE(csf_hashmap_contains(&map, "Xbc"));
    csf_hashmap_free(&map);
}

CSF_TEST(all_entries_survive_growth)
{
    static int values[500];
    csf_hashmap_t map;
    char key[16];
    (void)csf_hashmap_init(&map);
    for (int i = 0; i < 500; i++) {
        (void)snprintf(key, sizeof(key), "k%d", i);
        ASSERT_INT_EQ(CSF_OK, csf_hashmap_put(&map, key, &values[i]));
    }
    ASSERT_INT_EQ(500, map.size);
    ASSERT_TRUE(map.bucket_count > 500);
    for (int i = 0; i < 500; i++) {
        void *out = NULL;
        (void)snprintf(key, sizeof(key), "k%d", i);
        ASSERT_INT_EQ(CSF_OK, csf_hashmap_get(&map, key, &out));
        ASSERT_TRUE(out == &values[i]);
    }
    csf_hashmap_free(&map);
}

CSF_TEST(null_arguments_are_rejected)
{
    csf_hashmap_t map;
    ASSERT_INT_EQ(CSF_ERR_NULL, csf_hashmap_init(NULL));
    (void)csf_hashmap_init(&map);
    ASSERT_INT_EQ(CSF_ERR_NULL, csf_hashmap_put(&map, NULL, NULL));
    csf_hashmap_free(&map);
    csf_hashmap_free(&map); /* freeing twice is harmless */
    ASSERT_INT_EQ(CSF_ERR_NULL, csf_hashmap_put(&map, "key", NULL));
}

int main(void)
{
    CSF_RUN(put_get_replace_remove);
    CSF_RUN(keys_are_copied);
    CSF_RUN(all_entries_survive_growth);
    CSF_RUN(null_arguments_are_rejected);
    return csf_test_summary();
}
