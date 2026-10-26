#include "rbt.h"

int find_minimum(tree_t **root, data_t *min)
{
    tree_t *cur;
    if (!root || !*root || !min) return FAILURE;
    cur = *root;
    while (cur->left) cur = cur->left;
    *min = cur->data;
    return SUCCESS;
}

int find_maximum(tree_t **root, data_t *max)
{
    tree_t *cur;
    if (!root || !*root || !max) return FAILURE;
    cur = *root;
    while (cur->right) cur = cur->right;
    *max = cur->data;
    return SUCCESS;
}

int delete_minimum(tree_t **root)
{
    data_t value;
    if (find_minimum(root, &value) == FAILURE) return FAILURE;
    return delete(root, value);
}

int delete_maximum(tree_t **root)
{
    data_t value;
    if (find_maximum(root, &value) == FAILURE) return FAILURE;
    return delete(root, value);
}
