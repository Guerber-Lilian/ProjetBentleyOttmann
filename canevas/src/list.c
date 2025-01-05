#include "list.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <tree.h>

#include "util.h"

/********************************************************************
 * list_node_t
 ********************************************************************/

/**
 * Construit et initialise un nouveau nœud d'une liste doublement chaînée.
 * Le paramètre \p data correspond à la donnée à affecter au nouveau nœud.
 *
 * @param[in] data
 * @return le nouveau nœud créé
 */
static struct list_node_t *new_list_node(void *data) {
    struct list_node_t *node = malloc(sizeof(struct list_node_t));
    node->data = data;
    node->predecessor = NULL;
    node->successor = NULL;
    return node;
}

void *get_list_node_data(const struct list_node_t *node) {
    assert(node);
    return node->data;
}

struct list_node_t *get_successor(const struct list_node_t *node) {
    assert(node);
    return node->successor;
}

struct list_node_t *get_predecessor(const struct list_node_t *node) {
    assert(node);
    return node->predecessor;
}

void set_list_node_data(struct list_node_t *node, void *new_data) {
    assert(node);
    node->data = new_data;
}

void set_successor(struct list_node_t *node, struct list_node_t *new_successor) {
    assert(node);
    node->successor = new_successor;
}

void set_predecessor(struct list_node_t *node, struct list_node_t *new_predecessor) {
    assert(node);
    node->predecessor = new_predecessor;
}

/********************************************************************
 * list_t (Double-Linked List)
 ********************************************************************/

struct list_t *new_list() {
    struct list_t *res = malloc(sizeof(struct list_t));
    res->head = NULL;
    res->size = 0;
    res->tail = NULL;
    return res;
}

int list_is_empty(const struct list_t *L) {
    assert(L);
    return L->size == 0;
}

unsigned int get_list_size(const struct list_t *L) {
    assert(L);
    return L->size;
}

struct list_node_t *get_list_head(const struct list_t *L) {
    assert(L);
    return L->head;
}

struct list_node_t *get_list_tail(const struct list_t *L) {
    assert(L);
    return L->tail;
}

void increase_list_size(struct list_t *L) {
    assert(L);
    L->size++;
}

void decrease_list_size(struct list_t *L) {
    assert(L);
    L->size--;
}

void set_list_size(struct list_t *L, unsigned int new_size) {
    assert(L);
    L->size = new_size;
}

void set_list_head(struct list_t *L, struct list_node_t *new_head) {
    assert(L);
    L->head = new_head;
}

void set_list_tail(struct list_t *L, struct list_node_t *new_tail) {
    assert(L);
    L->tail = new_tail;
}

void delete_list(struct list_t *L, void (*freeData)(void *)) {
    assert(L);

    while (L->head != NULL) {
        struct list_node_t *temp = L->head->successor;
        if (freeData != NULL)
            freeData(L->head->data);
        free(L->head);
        L->head = temp;
    }
    L->head = NULL;
    L->tail = NULL;
    L->size = 0;
}

void view_list(const struct list_t *L, void (*viewData)(const void *)) {
    assert(L);

    struct list_node_t *view = L->head;
    printf("[");
    while (view != NULL) {
        if (viewData != NULL)
            viewData(view->data);

        if (view->successor != NULL)
            printf(";");

        view = view->successor;
    }
    printf("]");
}

void list_insert_first(struct list_t *L, void *data) {
    assert(L);
    // Creation d'une nouvelle tete valide
    struct list_node_t *first = new_list_node(data);
    first->successor = L->head;
    first->predecessor = NULL;

    // Mise a jour de la tete précédente
    if (L->size != 0)
        L->head->predecessor = first;

    // Mise a jour de la liste
    L->head = first;
    increase_list_size(L);
    if (L->size == 1)
        L->tail = L->head;
}

void list_insert_last(struct list_t *L, void *data) {
    assert(L);
    // Creation d'une nouvelle tete valide
    struct list_node_t *last = new_list_node(data);
    last->predecessor = L->tail;
    last->successor = NULL;

    // Mise a jour de la tete précédente
    if (L->size != 0)
        L->tail->successor = last;

    // Mise a jour de la liste
    L->tail = last;
    increase_list_size(L);
    if (L->size == 1)
        L->head = L->tail;
}

void list_insert_after(struct list_t *L, void *data, struct list_node_t *node) {
    assert(L);
    assert(node);
    // Creation d'une nouvelle tete valide
    if (node->successor == NULL)
        list_insert_last(L, data);
    else {
        struct list_node_t *after = new_list_node(data);
        after->successor = node->successor;
        after->predecessor = node;

        node->successor = after;
        after->successor->predecessor = after;

        increase_list_size(L);
    }
}

void *list_remove_first(struct list_t *L) {
    assert(L);
    assert(get_list_head(L) && get_list_tail(L));

    // Extraction de data avant deletion
    void *data = L->head->data;

    // Mise a jour de la liste
    if (L->size == 1)
        L->head = NULL;
    else {
        struct list_node_t *temp = L->head;
        L->head = L->head->successor;
        L->head->predecessor = NULL;
        temp->successor = NULL;
        free(temp);
    }
    decrease_list_size(L);

    return data;
}

void *list_remove_last(struct list_t *L) {
    assert(L);
    assert(get_list_head(L) && get_list_tail(L));

    // Extraction de data avant deletion
    void *data = L->tail->data;

    // Mise a jour de la liste
    if (L->size == 1)
        L->tail = NULL;
    else {
        struct list_node_t *temp = L->tail;
        L->tail = L->tail->predecessor;
        L->tail->successor = NULL;
        temp->predecessor = NULL;
        free(temp);
    }
    decrease_list_size(L);

    return data;
}

void *list_remove_node(struct list_t *L, struct list_node_t *node) {
    /* il pourrais y avoir un probléme avec les si l'on supprime un elm en tête ou en queue
     * a voir lors des test*/
    // Ouais t'avais raison, si on a en tete on a node->predecessor = NULL, et on peut pas faire NULL->sucessor
    assert(L);
    assert(get_list_head(L) && get_list_tail(L));

    if (node == L->head)
        return list_remove_first(L);
    if (node == L->tail)
        return list_remove_last(L);
    void *data = node->data;

    struct list_node_t *temp = node;
    node->predecessor->successor = node->successor;
    node->successor->predecessor = node->predecessor;

    temp->successor = NULL;
    temp->predecessor = NULL;
    free(temp);
    decrease_list_size(L);

    return data;
}

struct list_node_t *list_find_node(struct list_t *L, void *data) {
    assert(L);
    struct list_node_t *findNode = get_list_head(L);
    while (findNode != NULL) {
        if (get_list_node_data(findNode) == data)
            return findNode;
        findNode = get_successor(findNode);
    }
    return NULL;
}

void list_swap_nodes_data(struct list_node_t *node1, struct list_node_t *node2) {
    assert(node1);
    assert(node2);
    void *nodetemp = node1->data;
    node1->data = node2->data;
    node2->data = nodetemp;
}
