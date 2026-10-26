#ifndef RBT_H
#define RBT_H

#define SUCCESS 0
#define FAILURE -1
#define RED 1
#define BLACK 0

typedef int data_t;

typedef struct node
{
    struct node *left;
    data_t data;
    struct node *right;
    int color;
} tree_t;

int insert(tree_t **root, data_t item);
int delete(tree_t **root, data_t item);
int search(tree_t **root, data_t item);
int find_minimum(tree_t **root, data_t *min);
int find_maximum(tree_t **root, data_t *max);
int delete_minimum(tree_t **root);
int delete_maximum(tree_t **root);
void print_tree(tree_t *root);
void free_tree(tree_t *root);

#endif
