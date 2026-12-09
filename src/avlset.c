#include "avlset.h"
#include <stdlib.h>

typedef struct AvlNode {
    int32_t key;
    int height;
    uint32_t size;
    struct AvlNode *left;
    struct AvlNode *right;
} AvlNode;

struct AvlSet {
    AvlNode *root;
};

static int node_height(const AvlNode *node) {
    return node == NULL ? 0 : node->height;
}

static uint32_t node_size(const AvlNode *node) {
    return node == NULL ? 0 : node->size;
}

static void update_node(AvlNode *node) {
    int left_height = node_height(node->left);
    int right_height = node_height(node->right);
    node->height = 1 + (left_height > right_height ? left_height : right_height);
    node->size = 1 + node_size(node->left) + node_size(node->right);
}

static AvlNode *rotate_right(AvlNode *root) {
    AvlNode *new_root = root->left;
    root->left = new_root->right;
    new_root->right = root;
    update_node(root);
    update_node(new_root);
    return new_root;
}

static AvlNode *rotate_left(AvlNode *root) {
    AvlNode *new_root = root->right;
    root->right = new_root->left;
    new_root->left = root;
    update_node(root);
    update_node(new_root);
    return new_root;
}

static AvlNode *rebalance_node(AvlNode *root) {
    update_node(root);

    int balance = node_height(root->right) - node_height(root->left);

    if (balance < -1) {
        if (node_height(root->left->right) > node_height(root->left->left)) {
            root->left = rotate_left(root->left);
        }
        return rotate_right(root);
    }

    if (balance > 1) {
        if (node_height(root->right->left) > node_height(root->right->right)) {
            root->right = rotate_right(root->right);
        }
        return rotate_left(root);
    }

    return root;
}

static AvlNode *insert_node(AvlNode *root, AvlNode *new_node, bool *inserted) {
    if (root == NULL) {
        *inserted = true;
        return new_node;
    }

    if (new_node->key < root->key) {
        root->left = insert_node(root->left, new_node, inserted);
    } else if (new_node->key > root->key) {
        root->right = insert_node(root->right, new_node, inserted);
    } else {
        return root;
    }

    return rebalance_node(root);
}

static AvlNode *delete_node(AvlNode *root, int32_t key) {
    if (root == NULL) {
        return NULL;
    }

    if (key < root->key) {
        root->left = delete_node(root->left, key);
    } else if (key > root->key) {
        root->right = delete_node(root->right, key);
    } else {
        if (root->left == NULL) {
            AvlNode *right = root->right;
            free(root);
            return right;
        }
        if (root->right == NULL) {
            AvlNode *left = root->left;
            free(root);
            return left;
        }

        AvlNode *successor = root->right;
        while (successor->left != NULL) {
            successor = successor->left;
        }
        root->key = successor->key;
        root->right = delete_node(root->right, successor->key);
    }

    return rebalance_node(root);
}

static void clear_nodes(AvlNode *root) {
    if (root == NULL) {
        return;
    }
    clear_nodes(root->left);
    clear_nodes(root->right);
    free(root);
}

static uint32_t count_less(const AvlNode *root, int32_t key) {
    uint32_t count = 0;
    while (root != NULL) {
        if (root->key < key) {
            count += node_size(root->left) + 1;
            root = root->right;
        } else {
            root = root->left;
        }
    }
    return count;
}

static uint32_t count_less_or_equal(const AvlNode *root, int32_t key) {
    uint32_t count = 0;
    while (root != NULL) {
        if (root->key <= key) {
            count += node_size(root->left) + 1;
            root = root->right;
        } else {
            root = root->left;
        }
    }
    return count;
}

static int64_t sum_range(const AvlNode *root, int32_t left, int32_t right) {
    if (root == NULL) {
        return 0;
    }
    if (root->key < left) {
        return sum_range(root->right, left, right);
    }
    if (root->key > right) {
        return sum_range(root->left, left, right);
    }
    return (int64_t)root->key
        + sum_range(root->left, left, right)
        + sum_range(root->right, left, right);
}

static void collect_range(const AvlNode *root, int32_t left, int32_t right, int32_t *keys, uint32_t *count) {
    if (root == NULL) {
        return;
    }
    if (root->key > left) {
        collect_range(root->left, left, right, keys, count);
    }
    if (root->key >= left && root->key <= right) {
        keys[(*count)++] = root->key;
    }
    if (root->key < right) {
        collect_range(root->right, left, right, keys, count);
    }
}

AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

void avlset_clear(AvlSet *set) {
    if (set == NULL) {
        return;
    }
    clear_nodes(set->root);
    set->root = NULL;
}

void avlset_destroy(AvlSet *set) {
    if (set == NULL) {
        return;
    }
    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key) {
    if (set == NULL) {
        return;
    }

    AvlNode *new_node = (AvlNode *)malloc(sizeof(AvlNode));
    if (new_node == NULL) {
        return;
    }
    new_node->key = key;
    new_node->height = 1;
    new_node->size = 1;
    new_node->left = NULL;
    new_node->right = NULL;

    bool inserted = false;
    set->root = insert_node(set->root, new_node, &inserted);

    if (!inserted) {
        free(new_node);
    }
}

void avlset_delete(AvlSet *set, int32_t key) {
    if (set == NULL) {
        return;
    }
    set->root = delete_node(set->root, key);
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    if (set == NULL) {
        return false;
    }
    const AvlNode *current = set->root;
    while (current != NULL) {
        if (key < current->key) {
            current = current->left;
        } else if (key > current->key) {
            current = current->right;
        } else {
            return true;
        }
    }
    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    if (set == NULL) {
        return false;
    }
    const AvlNode *current = set->root;
    const AvlNode *best = NULL;
    while (current != NULL) {
        if (current->key > key) {
            best = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }
    if (best == NULL) {
        return false;
    }
    *result = best->key;
    return true;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    if (set == NULL) {
        return false;
    }
    const AvlNode *current = set->root;
    const AvlNode *best = NULL;
    while (current != NULL) {
        if (current->key < key) {
            best = current;
            current = current->right;
        } else {
            current = current->left;
        }
    }
    if (best == NULL) {
        return false;
    }
    *result = best->key;
    return true;
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    if (set == NULL) {
        return false;
    }
    const AvlNode *current = set->root;
    while (current != NULL) {
        uint32_t left_size = node_size(current->left);
        if (k < left_size) {
            current = current->left;
        } else if (k == left_size) {
            *result = current->key;
            return true;
        } else {
            k -= left_size + 1;
            current = current->right;
        }
    }
    return false;
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    if (set == NULL) {
        return 0;
    }
    return count_less(set->root, key);
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    if (set == NULL || left > right) {
        return 0;
    }
    return count_less_or_equal(set->root, right) - count_less(set->root, left);
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    if (set == NULL || left > right) {
        return 0;
    }
    return sum_range(set->root, left, right);
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    if (set == NULL || left > right) {
        return;
    }
    uint32_t count = avlset_range_count(set, left, right);
    if (count == 0) {
        return;
    }
    int32_t *keys = (int32_t *)malloc((size_t)count * sizeof(int32_t));
    if (keys == NULL) {
        return;
    }
    uint32_t found = 0;
    collect_range(set->root, left, right, keys, &found);
    for (uint32_t i = 0; i < found; i++) {
        avlset_delete(set, keys[i]);
    }
    free(keys);
}
