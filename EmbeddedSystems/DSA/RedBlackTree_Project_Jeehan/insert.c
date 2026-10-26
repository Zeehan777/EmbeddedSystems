#include <stdlib.h>
#include "rbt.h"

static int color_of(tree_t *node)
{
    return node ? node->color : BLACK;
}

static tree_t *rotate_left(tree_t *root)
{
    tree_t *right = root->right;
    root->right = right->left;
    right->left = root;
    right->color = root->color;
    root->color = RED;
    return right;
}

static tree_t *rotate_right(tree_t *root)
{
    tree_t *left = root->left;
    root->left = left->right;
    left->right = root;
    left->color = root->color;
    root->color = RED;
    return left;
}

static void flip_colors(tree_t *root)
{
    root->color = !root->color;

    if (root->left)
        root->left->color = !root->left->color;

    if (root->right)
        root->right->color = !root->right->color;
}

static tree_t *insert_node(tree_t *root, data_t item, int *status)
{
    if (!root)
    {
        tree_t *node = malloc(sizeof(*node));

        if (!node)
        {
            *status = -1;
            return NULL;
        }

        node->data = item;
        node->left = NULL;
        node->right = NULL;
        node->color = RED;
        *status = 1;
        return node;
    }

    if (item == root->data)
    {
        *status = 0;
        return root;
    }

    if (item < root->data)
    {
        tree_t *child = insert_node(root->left, item, status);

        if (*status != 1)
            return root;

        root->left = child;
    }
    else
    {
        tree_t *child = insert_node(root->right, item, status);

        if (*status != 1)
            return root;

        root->right = child;
    }

    if (color_of(root->right) == RED &&
        color_of(root->left) == BLACK)
        root = rotate_left(root);

    if (color_of(root->left) == RED &&
        color_of(root->left->left) == RED)
        root = rotate_right(root);

    if (color_of(root->left) == RED &&
        color_of(root->right) == RED)
        flip_colors(root);

    return root;
}

int insert(tree_t **root, data_t item)
{
    int status = 0;

    if (!root)
        return FAILURE;

    *root = insert_node(*root, item, &status);

    if (*root)
        (*root)->color = BLACK;

    return status == 1 ? SUCCESS : FAILURE;
}
