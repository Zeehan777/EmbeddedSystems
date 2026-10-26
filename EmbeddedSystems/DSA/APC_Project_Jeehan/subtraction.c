#include "apc.h"
#include <stdlib.h>

int dl_delete_first(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    if (*head == NULL)
        return FAILURE;

    temp = *head;

    if (*head == *tail)
    {
        *head = NULL;
        *tail = NULL;
        free(temp);
        return SUCCESS;
    }

    *head = (*head)->next;
    (*head)->prev = NULL;
    free(temp);

    return SUCCESS;
}

int dl_delete_list(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    *tail = NULL;

    return SUCCESS;
}

int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **headR, Dlist **tailR)
{
    Dlist *t1 = *tail1;
    Dlist *t2 = *tail2;
    int borrow = 0;
    int diff;

    (void)head1;
    (void)head2;

    while (t1 != NULL)
    {
        diff = t1->data - borrow;

        if (t2 != NULL)
        {
            diff -= t2->data;
            t2 = t2->prev;
        }

        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        if (dl_insert_first(headR, tailR, diff) == FAILURE)
            return FAILURE;

        t1 = t1->prev;
    }

    while (*headR != NULL &&
           (*headR)->data == 0 &&
           (*headR)->next != NULL)
    {
        if (dl_delete_first(headR, tailR) == FAILURE)
            return FAILURE;
    }

    if (*headR == NULL)
        return FAILURE;

    if ((*headR)->data == 0 &&
        (*headR)->next == NULL)
        return 0;

    return 1;
}