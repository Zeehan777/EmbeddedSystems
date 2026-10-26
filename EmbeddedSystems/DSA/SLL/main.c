#include<stdio.h>
#include<stdlib.h>

struct Node
{
    int data;
    struct Node *link;
};

int main()
{ 
    // Node1
    struct Node *newNode1 = (struct Node *)malloc(sizeof(struct Node));
    newNode1->data = 60;
    newNode1->link = NULL;

    // Node2
    struct Node *newNode2 = (struct Node *)malloc(sizeof(struct Node));
    newNode2->data = 20;
    newNode2->link = NULL;

    // Node3
    struct Node *newNode3 = (struct Node *)malloc(sizeof(struct Node));
    newNode3->data = 30;
    newNode3->link = NULL;

    newNode1->link = newNode2;
    newNode2->link = newNode3;

    struct Node *temp = newNode1;
    while (temp != NULL)
    {
        printf("%d-->", temp->data);
        temp = temp->link;
    }
    printf("NULL\n");
    
    return 0;
}