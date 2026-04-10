#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include "include/types.h"

typedef struct s_pqueue_element pqueue_element_t;

struct s_pqueue {
    pqueue_element_t *root;
};

struct s_pqueue_element {
    const void *data;
    pqueue_element_t *parent;
    pqueue_element_t *left;
    pqueue_element_t *right;
    priority_t priority;
    int height;
};

pqueue_t * pqueue_create() {
    pqueue_t* pqueue = (pqueue_t*)malloc(sizeof(pqueue_t));
   
    if (pqueue == NULL) {
        return NULL;
    }
    
    pqueue->root = NULL;
    
    return pqueue;
}

void free_node(pqueue_element_t *node) {
    if (!node) return;
    free_node(node->left);
    free_node(node->right);
    free(node);
}

void pqueue_free(pqueue_t *queue) {
    if (queue == NULL) return;
    free_node(queue->root);
    free(queue);
}

int get_height(pqueue_element_t* node) {
    return node ? node->height : 0;
}

void update_height(pqueue_element_t* node) {
    if (node) {
        int left_height = get_height(node->left);
        int right_height = get_height(node->right);
        node->height = 1 + (left_height > right_height ? left_height : right_height);
    }
}

int balance_factor(pqueue_element_t* node) {
    if (node == NULL) return 0;
    return get_height(node->left) - get_height(node->right);
}

pqueue_element_t* right_rotation(pqueue_element_t* y) {
    if (y == NULL || y->left == NULL) return y;

    pqueue_element_t *x = y->left;
    pqueue_element_t *T2 = x->right;
    pqueue_element_t *y_parent = y->parent;


    x->right = y;
    y->left = T2;
    

    x->parent = y_parent;
    y->parent = x;
    if (T2) T2->parent = y;

    update_height(y);
    update_height(x);

    if (y_parent) {
        if (y_parent->left == y) y_parent->left = x;
        else y_parent->right = x;
    }

    return x;
}

pqueue_element_t* left_rotation(pqueue_element_t* x) {
    if (x == NULL || x->right == NULL) return x;

    pqueue_element_t *y = x->right;
    pqueue_element_t *T2 = y->left;
    pqueue_element_t *x_parent = x->parent;

    y->left = x;
    x->right = T2;
    
    y->parent = x_parent;
    x->parent = y;
    if (T2) T2->parent = x;

    update_height(x);
    update_height(y);

    if (x_parent) {
        if (x_parent->left == x) x_parent->left = y;
        else x_parent->right = y;
    }

    return y;
}

void pqueue_insert(pqueue_t *queue, const void *data, priority_t priority) {
    if (queue == NULL) return;

    pqueue_element_t *current = queue->root;
    pqueue_element_t *parent = NULL;
    pqueue_element_t *newKey = (pqueue_element_t*)malloc(sizeof(pqueue_element_t));
    if (!newKey) return;

    newKey->priority = priority;
    newKey->parent = NULL;
    newKey->left = NULL;
    newKey->right = NULL;
    newKey->height = 1;
    newKey->data = data;

    while (current != NULL) {
        parent = current;
        int cmp = priority - current->priority;
        if (cmp < 0) {
            current = current->left;
        } else if (cmp > 0) {
            current = current->right;
        } else {
            current = current->right
        }
    }

    newKey->parent = parent;

    if (parent == NULL) {
        queue->root = newKey;
    } else if ((priority - parent->priority) < 0) {
        parent->left = newKey;
    } else {
        parent->right = newKey;
    }

    current = newKey->parent;

    while (current != NULL) {
        update_height(current);

        int balance = balance_factor(current);

        if (balance > 1) {
            if (balance_factor(current->left) < 0) {
                current->left = left_rotation(current->left);
            }
            pqueue_element_t* new_subtree_root = right_rotation(current);
            if (new_subtree_root->parent == NULL) {
                queue->root = new_subtree_root;
            }
            current = new_subtree_root;
        }
        else if (balance < -1) {
            if (balance_factor(current->right) > 0) {
                current->right = right_rotation(current->right);
            }
            pqueue_element_t* new_subtree_root = left_rotation(current);
            if (new_subtree_root->parent == NULL) {
                queue->root = new_subtree_root;
            }
            current = new_subtree_root;
        }
        current = current->parent;
    }
}

pqueue_element_t * pqueue_min(pqueue_t *queue) {
    if (queue == NULL || queue->root == NULL) return NULL;
    
    pqueue_element_t* current = queue->root;
    while (current->left != NULL) {
        current = current->left;
    }
    return current;
}

pqueue_element_t* balance_after_removal(pqueue_element_t* node, pqueue_t* queue) {
    if (!node) return node;
    
    int left_height = node->left ? node->left->height : 0;
    int right_height = node->right ? node->right->height : 0;
    node->height = 1 + (left_height > right_height ? left_height : right_height);
    
    int balance = balance_factor(node);
    
    if (balance > 1) {
        int left_balance = balance_factor(node->left);
        if (left_balance >= 0) {
            return right_rotation(node);
        }
        else {
            node->left = left_rotation(node->left);
            return right_rotation(node);
        }
    }
    
    if (balance < -1) {
        int right_balance = balance_factor(node->right);
        if (right_balance <= 0) {
            return left_rotation(node);
        }
        else {
            node->right = right_rotation(node->right);
            return left_rotation(node);
        }
    }
    
    return node;
}

const void * pqueue_extract_min(pqueue_t *queue) {
    if (queue == NULL) return NULL;
    pqueue_element_t *current = pqueue_min(queue);
    const void *data_to_show = NULL;
    
    assert(current != NULL && "Leere Warteschlange !");
    
    pqueue_element_t *balance_start = current->parent;
    
    if (current->left == NULL && current->right == NULL) {
        if (current->parent == NULL) {
            queue->root = NULL;
        } else if (current->parent->left == current) {
            current->parent->left = NULL;
        } else {
            current->parent->right = NULL;
        }
        data_to_show = current->data;
        free(current);
    }
    else if (current->left == NULL || current->right == NULL) {
        pqueue_element_t *child = current->left ? current->left : current->right;
        
        if (current->parent == NULL) {
            queue->root = child;
            child->parent = NULL;
        } else {
            if (current->parent->left == current) {
                current->parent->left = child;
            } else {
                current->parent->right = child;
            }
            child->parent = current->parent;
        }
        data_to_show = current->data;
        free(current);
    }
    
    while (balance_start != NULL) {
        pqueue_element_t *next_parent = balance_start->parent;
        balance_start = balance_after_removal(balance_start, queue);
        if (balance_start->parent == NULL) {
            queue->root = balance_start;
        }
        balance_start = next_parent;
    }
    return data_to_show;
}

bool pqueue_empty(pqueue_t *queue) {
    if (queue == NULL) return true;
    else if (queue->root == NULL) return true;
    else return false;
}

size_t pqueue_size(pqueue_t *queue) {
    if (queue == NULL) return 0;
    size_t size_of_queue = 0;
    pqueue_element_t *prev = NULL;
    pqueue_element_t *current = queue->root;
    pqueue_element_t *next;
    
    while (current != NULL) {
        if (prev == current->parent) {
            size_of_queue++;
            
            if (current->left != NULL) {
                next = current->left;
            } else {
                if (current->right != NULL) {
                    next = current->right;
                } else {
                    next = current->parent;
                }
            }
        }
        else if (prev == current->left) {
            if (current->right != NULL) {
                next = current->right;
            } else {
                next = current->parent;
            }
        } else {
            next = current->parent;
        }
        prev = current;
        current = next;
    }
    return size_of_queue;
}

const void * pqueue_peek(pqueue_t *queue) {
    if (queue == NULL) return NULL;
    pqueue_element_t *current = pqueue_min(queue);
    if (current == NULL) {
        return NULL;
    }
    const void *data_to_show = current->data;
    return data_to_show;
}