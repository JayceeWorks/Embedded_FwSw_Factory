/* Intrusive circular doubly linked list: embed csf_list_node_t in your own struct.
 * The list never allocates; the caller owns every node. */
#ifndef CSF_LIST_H
#define CSF_LIST_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct csf_list_node {
    struct csf_list_node *prev;
    struct csf_list_node *next;
} csf_list_node_t;

typedef struct {
    csf_list_node_t head; /* sentinel */
    size_t size;
} csf_list_t;

/* Gets the struct that contains the given node. */
#define CSF_CONTAINER_OF(ptr, type, member) ((type *)(void *)((char *)(ptr)-offsetof(type, member)))

/* The current node must not be removed inside the loop body. */
/* NOLINTBEGIN(bugprone-macro-parentheses): a declared name cannot be parenthesised */
#define CSF_LIST_FOREACH(it, list) \
    for (csf_list_node_t *it = (list)->head.next; it != &(list)->head; it = it->next)
/* NOLINTEND(bugprone-macro-parentheses) */

void csf_list_init(csf_list_t *list);
bool csf_list_empty(const csf_list_t *list);
void csf_list_push_front(csf_list_t *list, csf_list_node_t *node);
void csf_list_push_back(csf_list_t *list, csf_list_node_t *node);
/* Returns NULL when the list is empty. */
csf_list_node_t *csf_list_pop_front(csf_list_t *list);
/* node must currently be a member of list. */
void csf_list_remove(csf_list_t *list, csf_list_node_t *node);

#ifdef __cplusplus
}
#endif

#endif /* CSF_LIST_H */
