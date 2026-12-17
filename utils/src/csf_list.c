#include "csf/csf_list.h"

static void insert_after(csf_list_t *list, csf_list_node_t *pos, csf_list_node_t *node)
{
    node->prev = pos;
    node->next = pos->next;
    pos->next->prev = node;
    pos->next = node;
    list->size++;
}

void csf_list_init(csf_list_t *list)
{
    list->head.prev = &list->head;
    list->head.next = &list->head;
    list->size = 0;
}

bool csf_list_empty(const csf_list_t *list)
{
    return list->size == 0;
}

void csf_list_push_front(csf_list_t *list, csf_list_node_t *node)
{
    insert_after(list, &list->head, node);
}

void csf_list_push_back(csf_list_t *list, csf_list_node_t *node)
{
    insert_after(list, list->head.prev, node);
}

csf_list_node_t *csf_list_pop_front(csf_list_t *list)
{
    if (csf_list_empty(list)) {
        return NULL;
    }
    csf_list_node_t *node = list->head.next;
    csf_list_remove(list, node);
    return node;
}

void csf_list_remove(csf_list_t *list, csf_list_node_t *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = NULL;
    node->next = NULL;
    list->size--;
}
