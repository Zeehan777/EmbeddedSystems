
#include <stdio.h>
#include "rbt.h"

int main(void)
{
    tree_t *root = NULL;
    data_t data;
    data_t result;
    int choice;
    int status;

    while (1)
    {
        printf("\n--- Red-Black Tree ---\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Search\n");
        printf("4. Find Minimum\n");
        printf("5. Delete Minimum\n");
        printf("6. Find Maximum\n");
        printf("7. Delete Maximum\n");
        printf("8. Display Tree\n");
        printf("9. Exit\n");
        printf("Choose: ");

        if (scanf("%d", &choice) != 1)
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;
            printf("Invalid input.\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                printf("Enter data: ");
                if (scanf("%d", &data) != 1)
                {
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF)
                        ;
                    printf("Invalid input.\n");
                    break;
                }

                status = insert(&root, data);
                if (status == SUCCESS)
                    printf("Inserted successfully.\n");
                else
                    printf("Insertion failed (duplicate or memory error).\n");
                break;

            case 2:
                printf("Enter data to delete: ");
                if (scanf("%d", &data) != 1)
                {
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF)
                        ;
                    printf("Invalid input.\n");
                    break;
                }

                status = delete(&root, data);
                if (status == SUCCESS)
                    printf("Deleted successfully.\n");
                else
                    printf("Data not found.\n");
                break;

            case 3:
                printf("Enter data to search: ");
                if (scanf("%d", &data) != 1)
                {
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF)
                        ;
                    printf("Invalid input.\n");
                    break;
                }

                status = search(&root, data);
                if (status == SUCCESS)
                    printf("Data found.\n");
                else
                    printf("Data not found.\n");
                break;

            case 4:
                status = find_minimum(&root, &result);
                if (status == SUCCESS)
                    printf("Minimum: %d\n", result);
                else
                    printf("Tree is empty.\n");
                break;

            case 5:
                status = delete_minimum(&root);
                if (status == SUCCESS)
                    printf("Minimum deleted.\n");
                else
                    printf("Tree is empty.\n");
                break;

            case 6:
                status = find_maximum(&root, &result);
                if (status == SUCCESS)
                    printf("Maximum: %d\n", result);
                else
                    printf("Tree is empty.\n");
                break;

            case 7:
                status = delete_maximum(&root);
                if (status == SUCCESS)
                    printf("Maximum deleted.\n");
                else
                    printf("Tree is empty.\n");
                break;

            case 8:
                if (root == NULL)
                    printf("Tree is empty.\n");
                else
                    print_tree(root);
                printf("\n");
                break;

            case 9:
                free_tree(root);
                printf("Exiting program.\n");
                return 0;

            default:
                printf("Invalid option.\n");
        }
    }
}