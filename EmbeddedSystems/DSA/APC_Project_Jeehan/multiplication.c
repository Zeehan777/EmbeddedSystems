#include "apc.h"
#include <stdlib.h>

int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR, Dlist **tailR,
                   Dlist **headR2, Dlist **tailR2,
                   char *argv[])
{
    Dlist *temp1;
    Dlist *temp2;
    int len1 = 0;
    int len2 = 0;
    int i;
    int j;
    int carry;
    int product;
    int *num1;
    int *num2;
    int *result;

    (void)tail1;
    (void)tail2;
    (void)argv;

    temp1 = *head1;

    while (temp1 != NULL)
    {
        len1++;
        temp1 = temp1->next;
    }

    temp2 = *head2;

    while (temp2 != NULL)
    {
        len2++;
        temp2 = temp2->next;
    }

    num1 = malloc(sizeof(int) * len1);
    num2 = malloc(sizeof(int) * len2);
    result = calloc((size_t)(len1 + len2), sizeof(int));

    if (num1 == NULL || num2 == NULL || result == NULL)
    {
        free(num1);
        free(num2);
        free(result);
        return FAILURE;
    }

    temp1 = *head1;
    i = 0;

    while (temp1 != NULL)
    {
        num1[i] = temp1->data;
        i++;
        temp1 = temp1->next;
    }

    temp2 = *head2;
    i = 0;

    while (temp2 != NULL)
    {
        num2[i] = temp2->data;
        i++;
        temp2 = temp2->next;
    }

    for (i = len1 - 1; i >= 0; i--)
    {
        carry = 0;

        for (j = len2 - 1; j >= 0; j--)
        {
            product = num1[i] * num2[j]
                    + result[i + j + 1]
                    + carry;

            result[i + j + 1] = product % 10;
            carry = product / 10;
        }

        result[i] += carry;
    }

    while (*headR != NULL)
    {
        dl_delete_first(headR, tailR);
    }

    i = 0;

    while (i < len1 + len2 - 1 && result[i] == 0)
    {
        i++;
    }

    for (; i < len1 + len2; i++)
    {
        if (dl_insert_last(headR, tailR, result[i]) == FAILURE)
        {
            free(num1);
            free(num2);
            free(result);
            return FAILURE;
        }
    }

    /*
     * main.c prints headR2 for multiplication,
     * so move the calculated result from headR to headR2.
     */
    *headR2 = *headR;
    *tailR2 = *tailR;

    *headR = NULL;
    *tailR = NULL;

    free(num1);
    free(num2);
    free(result);

    return SUCCESS;
}