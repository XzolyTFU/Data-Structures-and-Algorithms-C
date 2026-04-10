#include <stdio.h>
#include <stdlib.h>
#include "include/types.h"

struct s_dl_list_element {
    void *data;
    dl_list_element_t *next;
    dl_list_element_t *prev;
};

struct s_dl_list {
    dl_list_element_t *head;
    dl_list_element_t *tail;
    size_t length;
};

dl_list_t* dlist_create(void) {
    dl_list_t *list = (dl_list_t*)malloc(sizeof(dl_list_t));
    if (list == NULL) {
        return NULL;
    }
    list->head = NULL;
    list->tail = NULL;
    list->length = 0;
    return list;
}

void dlist_free(dl_list_t* list) {
    if (list == NULL) {
        return;
    }
    dl_list_element_t *current = list->head;
    dl_list_element_t *next_node;
    while (current != NULL) {
        next_node = current->next;
        free(current);
        current = next_node;
    }
    free(list);
}

void dlist_append(dl_list_t *list, void *data) {
    if (list == NULL) {
        return;
    }
    dl_list_element_t *new_element = (dl_list_element_t*)malloc(sizeof(dl_list_element_t));
    if (new_element == NULL) {
        return;
    }
    new_element->data = data;
    new_element->next = NULL;
    new_element->prev = list->tail;

    if (list->tail == NULL) {
        list->head = new_element;
        list->tail = new_element;
    } else {
        list->tail->next = new_element;
        list->tail = new_element;
    }
    list->length++;
}

size_t dlist_length(const dl_list_t *list) {
    if (list == NULL) {
        return 0;
    }
    return list->length;
}

dl_list_element_t* dlist_element_at(dl_list_t *list, int position) {
    if (list == NULL || position < 0 || (size_t)position >= list->length) {
        return NULL;
    }
    dl_list_element_t *current;
    if ((size_t)position < list->length / 2) {
        current = list->head;
        for (int i = 0; i < position; i++) {
            if (current == NULL) return NULL;
            current = current->next;
        }
    } else {
        current = list->tail;
        for (size_t i = 0; i < (list->length - 1 - (size_t)position); i++) {
            if (current == NULL) return NULL;
            current = current->prev;
        }
    }
    return current;
}

void* dlist_element_data(dl_list_t *list, dl_list_element_t* element) {
    (void)list;
    if (element == NULL) {
        return NULL;
    }
    return element->data;
}

dl_list_element_t* dlist_element_next(dl_list_t *list, dl_list_element_t* element) {
    (void)list;
    if (element == NULL) {
        return NULL;
    }
    return element->next;
}

dl_list_element_t* dlist_element_previous(dl_list_t *list, dl_list_element_t* element) {
    (void)list;
    if (element == NULL) {
        return NULL;
    }
    return element->prev;
}

void* dlist_get(dl_list_t *list, int position) {
    dl_list_element_t *element = dlist_element_at(list, position);
    if (element != NULL) {
        return dlist_element_data(list, element);
    }
    return NULL;
}

void dlist_sort(dl_list_t *list, compare_function_t cmp) {
    if (list == NULL || list->head == NULL || list->head->next == NULL) {
        return;
    }

    dl_list_element_t *current_outer = list->head->next;

    while (current_outer != NULL) {
        dl_list_element_t *node_to_insert = current_outer;
        dl_list_element_t *next_outer_node = current_outer->next;

        dl_list_element_t *insertion_scan_node = node_to_insert->prev;
        while (insertion_scan_node != NULL && cmp(insertion_scan_node->data, node_to_insert->data) > 0) {
            insertion_scan_node = insertion_scan_node->prev;
        }

        if (insertion_scan_node != node_to_insert->prev) {
            if (node_to_insert->prev != NULL) {
                node_to_insert->prev->next = node_to_insert->next;
            }
            if (node_to_insert->next != NULL) {
                node_to_insert->next->prev = node_to_insert->prev;
            } else {
                list->tail = node_to_insert->prev;
            }

            if (insertion_scan_node == NULL) {
                node_to_insert->prev = NULL;
                node_to_insert->next = list->head;
                if (list->head != NULL) {
                    list->head->prev = node_to_insert;
                }
                list->head = node_to_insert;
            } else {
                node_to_insert->prev = insertion_scan_node;
                node_to_insert->next = insertion_scan_node->next;
                if (insertion_scan_node->next != NULL) {
                    insertion_scan_node->next->prev = node_to_insert;
                }
                insertion_scan_node->next = node_to_insert;
                if (node_to_insert->next == NULL) {
                    list->tail = node_to_insert;
                }
            }
        }
        current_outer = next_outer_node;
    }
}



int compare_ints(void* a, void* b) {
    int x = *(int *)a;
    int y = *(int *)b;
    
    return x-y;
}




void dlist_insert_sorted(dl_list_t *list, void *data, compare_function_t cmp) {
    if (list == NULL || data == NULL || cmp == NULL) return;

    dl_list_element_t *new_node = (dl_list_element_t*)malloc(sizeof(dl_list_element_t));
    if (!new_node) return;
    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = NULL;

    dl_list_element_t *current = list->head;

    // Insert at head if list is empty or data is smallest
    if (current == NULL || cmp(data, current->data) < 0) {
        new_node->next = current;
        if (current) current->prev = new_node;
        list->head = new_node;
        if (list->tail == NULL) list->tail = new_node;
        list->length++;
        return;
    }

    while (current->next && cmp(data, current->next->data) > 0) {
        current = current->next;
    }

    new_node->next = current->next;
    new_node->prev = current;

    if (current->next) {
        current->next->prev = new_node;
    } else {
        list->tail = new_node;
    }

    current->next = new_node;
    list->length++;
}

int dlist_find_sorted(dl_list_t *list, void *data, compare_function_t cmp) {
    if (list == NULL || data == NULL || cmp == NULL) {
        return -1;
    }

    int left = 0;
    int right = (int)list->length - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        dl_list_element_t *mid_element = dlist_element_at(list, mid);
        if (mid_element == NULL) {
            return -1;
        }

        int result = cmp(data, mid_element->data);
        if (result == 0) {
            return mid;
        } else if (result < 0) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    return -1; // Not found
}
