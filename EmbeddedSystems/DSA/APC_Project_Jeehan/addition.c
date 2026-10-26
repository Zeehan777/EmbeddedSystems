#include "apc.h"
#include <stdlib.h>

int dl_insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return FAILURE;

    new->prev = NULL;
    new->next = NULL;
    new->data = data;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }

    new->next = *head;
    (*head)->prev = new;
    *head = new;

    return SUCCESS;
}

int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR)
{
    Dlist *t1 = *tail1;
    Dlist *t2 = *tail2;
    int carry = 0;
    int sum;

    (void)head1;
    (void)head2;

    while (t1 != NULL || t2 != NULL)
    {
        sum = carry;

        if (t1 != NULL)
        {
            sum += t1->data;
            t1 = t1->prev;
        }

        if (t2 != NULL)
        {
            sum += t2->data;
            t2 = t2->prev;
        }

        carry = sum / 10;

        if (dl_insert_first(headR, tailR, sum % 10) == FAILURE)
            return FAILURE;
    }

    if (carry != 0)
    {
        if (dl_insert_first(headR, tailR, carry) == FAILURE)
            return FAILURE;
    }

    return SUCCESS;
}