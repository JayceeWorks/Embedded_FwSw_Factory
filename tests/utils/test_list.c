#include "csf/csf_list.h"
#include "csf_test.h"

typedef struct {
    int value;
    csf_list_node_t node;
} item_t;

static int value_of(csf_list_node_t *node)
{
    return CSF_CONTAINER_OF(node, item_t, node)->value;
}

CSF_TEST(push_and_iterate_in_order)
{
    csf_list_t list;
    item_t items[3] = {{1, {NULL, NULL}}, {2, {NULL, NULL}}, {3, {NULL, NULL}}};
    csf_list_init(&list);
    ASSERT_TRUE(csf_list_empty(&list));
    csf_list_push_back(&list, &items[1].node);
    csf_list_push_back(&list, &items[2].node);
    csf_list_push_front(&list, &items[0].node);
    int expected = 1;
    CSF_LIST_FOREACH(it, &list)
    {
        ASSERT_INT_EQ(expected, value_of(it));
        expected++;
    }
    ASSERT_INT_EQ(4, expected);
    ASSERT_INT_EQ(3, list.size);
}

CSF_TEST(remove_middle_then_pop)
{
    csf_list_t list;
    item_t items[3] = {{1, {NULL, NULL}}, {2, {NULL, NULL}}, {3, {NULL, NULL}}};
    csf_list_init(&list);
    for (int i = 0; i < 3; i++) {
        csf_list_push_back(&list, &items[i].node);
    }
    csf_list_remove(&list, &items[1].node);
    csf_list_node_t *node = csf_list_pop_front(&list);
    ASSERT_NOT_NULL(node);
    ASSERT_INT_EQ(1, value_of(node));
    node = csf_list_pop_front(&list);
    ASSERT_NOT_NULL(node);
    ASSERT_INT_EQ(3, value_of(node));
    ASSERT_NULL(csf_list_pop_front(&list));
    ASSERT_TRUE(csf_list_empty(&list));
}

int main(void)
{
    CSF_RUN(push_and_iterate_in_order);
    CSF_RUN(remove_middle_then_pop);
    return csf_test_summary();
}
