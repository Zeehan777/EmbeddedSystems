#include <stdio.h>
#include <stdlib.h>
#include "rbt.h"

void print_tree(tree_t *root)
{
    if (!root)
        return;

    printf("(");
    print_tree(root->left);
    printf("%d:%s", root->data,
           root->color == RED ? "RED" : "BLACK");
    print_tree(root->right);
    printf(")");
}

void free_tree(tree_t *root)
{
    if (!root)
        return;

    free_tree(root->left);
    free_tree(root->right);
    free(root);
}