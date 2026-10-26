#include "apc.h"
#include <stdio.h>

int division(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR,
             char *argv[])
{
    Dlist *t1;
    Dlist *t2;
    int c1;
    int c2;
    int quotient = 0;
    int sign = 0;

    if (argv[1][0] == '-')
        sign++;

    if (argv[3][0] == '-')
        sign++;

    if (*head2 == NULL)
    {
        printf("NOT DEFINED / INFINITY\n");
        return FAILURE;
    }

    if ((*head2)->data == 0 &&
        (*head2)->next == NULL)
    {
        printf("NOT DEFINED / INFINITY\n");
        return FAILURE;
    }

    c1 = 0;
    c2 = 0;

    t1 = *head1;
    t2 = *head2;

    while (t1 != NULL)
    {
        c1++;
        t1 = t1->next;
    }

    while (t2 != NULL)
    {
        c2++;
        t2 = t2->next;
    }

    if (c2 > c1)
    {
        printf("0\n");
        return SUCCESS;
    }

    if (c1 == c2)
    {
        t1 = *head1;
        t2 = *head2;

        while (t1 != NULL &&
               t2 != NULL &&
               t1->data == t2->data)
        {
            t1 = t1->next;
            t2 = t2->next;
        }

        if (t1 != NULL &&
            t2 != NULL &&
            t1->data < t2->data)
        {
            printf("0\n");
            return SUCCESS;
        }

        if (t1 == NULL && t2 == NULL)
        {
            printf("1\n");
            return SUCCESS;
        }
    }

    while (1)
    {
        if (subtraction(head1, tail1,
                        head2, tail2,
                        headR, tailR) == FAILURE)
            return FAILURE;

        dl_delete_list(head1, tail1);

        *head1 = *headR;
        *tail1 = *tailR;

        *headR = NULL;
        *tailR = NULL;

        quotient++;

        c1 = 0;
        c2 = 0;

        t1 = *head1;
        t2 = *head2;

        while (t1 != NULL)
        {
            c1++;
            t1 = t1->next;
        }

        while (t2 != NULL)
        {
            c2++;
            t2 = t2->next;
        }

        if (c1 < c2)
            break;

        if (c1 == c2)
        {
            t1 = *head1;
            t2 = *head2;

            while (t1 != NULL &&
                   t2 != NULL &&
                   t1->data == t2->data)
            {
                t1 = t1->next;
                t2 = t2->next;
            }

            if (t1 != NULL &&
                t2 != NULL &&
                t1->data < t2->data)
            {
                break;
            }
        }
    }

    if (sign == 1 && quotient != 0)
        printf("-");

    printf("%d\n", quotient);

    return SUCCESS;
}