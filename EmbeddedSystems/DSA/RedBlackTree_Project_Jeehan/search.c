#include "rbt.h"

int search(tree_t **root, data_t item)
{
    tree_t *cur;
    if (!root) return FAILURE;
    cur = *root;
    while (cur) {
        if (item == cur->data) return SUCCESS;
        cur = item < cur->data ? cur->left : cur->right;
    }
    return FAILURE;
}
