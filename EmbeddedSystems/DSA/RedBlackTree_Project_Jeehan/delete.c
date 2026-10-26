#include <stdlib.h>
#include "rbt.h"

static int is_red(tree_t *node)
{
    return node && node->color == RED;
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

static tree_t *move_red_left(tree_t *root)
{
    flip_colors(root);

    if (root->right && is_red(root->right->left))
    {
        root->right = rotate_right(root->right);
        root = rotate_left(root);
        flip_colors(root);
    }

    return root;
}

static tree_t *move_red_right(tree_t *root)
{
    flip_colors(root);

    if (root->left && is_red(root->left->left))
    {
        root = rotate_right(root);
        flip_colors(root);
    }

    return root;
}

static tree_t *fix_up(tree_t *root)
{
    if (is_red(root->right))
        root = rotate_left(root);

    if (is_red(root->left) && is_red(root->left->left))
        root = rotate_right(root);

    if (is_red(root->left) && is_red(root->right))
        flip_colors(root);

    return root;
}

static tree_t *minimum_node(tree_t *root)
{
    while (root->left)
        root = root->left;

    return root;
}

static tree_t *delete_min_node(tree_t *root)
{
    if (!root->left)
    {
        free(root);
        return NULL;
    }

    if (!is_red(root->left) && !is_red(root->left->left))
        root = move_red_left(root);

    root->left = delete_min_node(root->left);

    return fix_up(root);
}

static tree_t *delete_node(tree_t *root, data_t item)
{
    if (item < root->data)
    {
        if (root->left &&
            !is_red(root->left) &&
            !is_red(root->left->left))
            root = move_red_left(root);

        root->left = delete_node(root->left, item);
    }
    else
    {
        if (is_red(root->left))
            root = rotate_right(root);

        if (item == root->data && !root->right)
        {
            free(root);
            return NULL;
        }

        if (root->right &&
            !is_red(root->right) &&
            !is_red(root->right->left))
            root = move_red_right(root);

        if (item == root->data)
        {
            tree_t *successor = minimum_node(root->right);
            root->data = successor->data;
            root->right = delete_min_node(root->right);
        }
        else
        {
            root->right = delete_node(root->right, item);
        }
    }

    return fix_up(root);
}

int delete(tree_t **root, data_t item)
{
    tree_t *current;

    if (!root || !*root)
        return FAILURE;

    current = *root;

    while (current)
    {
        if (item == current->data)
            break;

        current = item < current->data
                      ? current->left
                      : current->right;
    }

    if (!current)
        return FAILURE;

    if (!is_red((*root)->left) && !is_red((*root)->right))
        (*root)->color = RED;

    *root = delete_node(*root, item);

    if (*root)
        (*root)->color = BLACK;

    return SUCCESS;
}
