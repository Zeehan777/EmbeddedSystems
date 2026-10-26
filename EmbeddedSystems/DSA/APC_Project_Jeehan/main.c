#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "apc.h"

int input_validate(int argc, char *argv[])
{
    if (argc != 4)
        return FAILURE;

    if (argv[2][0] == '+' ||
        argv[2][0] == '-' ||
        argv[2][0] == 'x' ||
        argv[2][0] == '/')
        return SUCCESS;

    return FAILURE;
}

int dl_insert_last(Dlist **head, Dlist **tail, int data)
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

    new->prev = *tail;
    (*tail)->next = new;
    *tail = new;

    return SUCCESS;
}

void insert_list(char *argv[],
                 Dlist **head1, Dlist **tail1,
                 Dlist **head2, Dlist **tail2)
{
    int i;
    int num;

    for (i = 0; argv[1][i] != '\0'; i++)
    {
        if (argv[1][i] >= '0' &&
            argv[1][i] <= '9')
        {
            num = argv[1][i] - '0';
            dl_insert_last(head1, tail1, num);
        }
    }

    for (i = 0; argv[3][i] != '\0'; i++)
    {
        if (argv[3][i] >= '0' &&
            argv[3][i] <= '9')
        {
            num = argv[3][i] - '0';
            dl_insert_last(head2, tail2, num);
        }
    }
}

void print_list(Dlist *head)
{
    if (head == NULL)
    {
        printf("INFO : List is empty\n");
        return;
    }

    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }

    printf("\n");
}

int compare_lists(Dlist *head1, Dlist *head2)
{
    int count1 = 0;
    int count2 = 0;
    Dlist *temp1 = head1;
    Dlist *temp2 = head2;

    while (temp1 != NULL)
    {
        count1++;
        temp1 = temp1->next;
    }

    while (temp2 != NULL)
    {
        count2++;
        temp2 = temp2->next;
    }

    if (count1 > count2)
        return 1;

    if (count1 < count2)
        return -1;

    temp1 = head1;
    temp2 = head2;

    while (temp1 != NULL && temp2 != NULL)
    {
        if (temp1->data > temp2->data)
            return 1;

        if (temp1->data < temp2->data)
            return -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0;
}

void swap_lists(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2)
{
    Dlist *temp;

    temp = *head1;
    *head1 = *head2;
    *head2 = temp;

    temp = *tail1;
    *tail1 = *tail2;
    *tail2 = temp;
}

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL;
    Dlist *tail1 = NULL;
    Dlist *head2 = NULL;
    Dlist *tail2 = NULL;
    Dlist *headR = NULL;
    Dlist *tailR = NULL;
    Dlist *headR2 = NULL;
    Dlist *tailR2 = NULL;

    int cmp;
    int result;
    int sign1;
    int sign2;
    char op;

    if (input_validate(argc, argv) == FAILURE)
    {
        printf("Invalid Input\n");
        return FAILURE;
    }

    sign1 = (argv[1][0] == '-');
    sign2 = (argv[3][0] == '-');
    op = argv[2][0];

    insert_list(argv,
                &head1, &tail1,
                &head2, &tail2);

    if (head1 == NULL || head2 == NULL)
    {
        printf("Invalid number\n");
        return FAILURE;
    }

    cmp = compare_lists(head1, head2);

    switch (op)
    {
        case '+':
        {
            if (sign1 == sign2)
            {
                result = addition(&head1, &tail1,
                                  &head2, &tail2,
                                  &headR, &tailR);

                if (result == SUCCESS)
                {
                    printf("Addition of 2 numbers is : ");

                    if (sign1)
                        printf("-");

                    print_list(headR);
                }
            }
            else
            {
                if (cmp == 0)
                {
                    printf("Addition of 2 numbers is : 0\n");
                }
                else if (cmp > 0)
                {
                    subtraction(&head1, &tail1,
                                &head2, &tail2,
                                &headR, &tailR);

                    printf("Addition of 2 numbers is : ");

                    if (sign1)
                        printf("-");

                    print_list(headR);
                }
                else
                {
                    subtraction(&head2, &tail2,
                                &head1, &tail1,
                                &headR, &tailR);

                    printf("Addition of 2 numbers is : ");

                    if (sign2)
                        printf("-");

                    print_list(headR);
                }
            }

            break;
        }

        case '-':
        {
            if (sign1 != sign2)
            {
                addition(&head1, &tail1,
                         &head2, &tail2,
                         &headR, &tailR);

                printf("Subtraction of 2 numbers is : ");

                if (sign1)
                    printf("-");

                print_list(headR);
            }
            else
            {
                if (cmp == 0)
                {
                    printf("Subtraction of 2 numbers is : 0\n");
                }
                else if (cmp > 0)
                {
                    subtraction(&head1, &tail1,
                                &head2, &tail2,
                                &headR, &tailR);

                    printf("Subtraction of 2 numbers is : ");

                    if (sign1)
                        printf("-");

                    print_list(headR);
                }
                else
                {
                    subtraction(&head2, &tail2,
                                &head1, &tail1,
                                &headR, &tailR);

                    printf("Subtraction of 2 numbers is : ");

                    if (!sign1)
                        printf("-");

                    print_list(headR);
                }
            }

            break;
        }

        case 'x':
        {
            printf("Multiplication of two number is : ");

            multiplication(&head1, &tail1,
                           &head2, &tail2,
                           &headR, &tailR,
                           &headR2, &tailR2,
                           argv);

            if (sign1 != sign2)
                printf("-");

            print_list(headR2);

            break;
        }

        case '/':
        {
            printf("Division of 2 numbers is : ");

            division(&head1, &tail1,
                     &head2, &tail2,
                     &headR, &tailR,
                     argv);

            break;
        }

        default:
            printf("Invalid Input\n");
    }

    dl_delete_list(&head1, &tail1);
    dl_delete_list(&head2, &tail2);
    dl_delete_list(&headR, &tailR);
    dl_delete_list(&headR2, &tailR2);

    return SUCCESS;
}