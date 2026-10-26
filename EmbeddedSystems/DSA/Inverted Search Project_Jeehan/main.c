#include "inverted_index.h"

int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		printf(RED "ERROR: Invalid number of Arguments.\n" RESET);
		printf(YELLOW "INFO: Usage ./inverted_index <file.txt> <file1.txt> ...\n" RESET);
	}
	else
	{
		command_handler(argv);
	}

	return 0;
}

int command_handler(char *argv[])
{
	file_node_t *files_H = NULL;
	main_node_t *HT[SIZE] = {NULL};
	int ret, option, flag = 0;
	char choice;

	validate_n_store_filenames(&files_H, argv);

	do
	{
		printf("-----------------------------------------------------------------------\n");
		printf(GREEN "INFO: The List of Operations are as follows:\n1. Create Database\n2. Display Database\n3. Search Database\n4. Update Database\n5. Save Database\n" RESET);
		printf(BLUE "INPUT: Enter the Operation to be performed: " RESET);
		scanf("%d", &option);

		switch(option)
		{
			case 1:
				if (flag == 0)
				{
					ret = create_DB(files_H, HT);

					if (ret == SUCCESS)
						printf(GREEN "INFO: Database Creation Successful.\n" RESET);

					flag = 1;
				}
				else
				{
					printf(RED "ERROR: Create Database Operation can only be called once while passing the Command Line Arguments.\n" RESET);
				}
				break;

			case 2:
				ret = display_DB(HT);

				if (ret == FAILURE)
					printf(YELLOW "INFO: The Database is Empty.\n" RESET);
				break;

			case 3:
			{
				char word[BUFF_SIZE];

				printf(PURPLE "INPUT: Enter the word to be searched: " RESET);
				scanf("%254s", word);

				ret = search_DB(HT, word);

				if (ret == SUCCESS)
					printf(GREEN "INFO: Word Search Successful.\n" RESET);

				break;
			}

			case 4:
			{
				char f_name[NAMELENGTH];

				if (flag == 1)
				{
					printf(PURPLE "INPUT: Enter the File Name to be Updated in the Database: " RESET);
					scanf("%49s", f_name);

					ret = update_DB(&files_H, HT, f_name);

					if (ret == SUCCESS)
						printf(GREEN "INFO: Database Update Successful.\n" RESET);
				}
				else
				{
					printf(RED "ERROR: Create Database Operation shall be called before trying to call the Update Database Operation.\n" RESET);
				}

				break;
			}

			case 5:
			{
				char f_name[NAMELENGTH];

				printf(PURPLE "INPUT: Enter the File Name to which the Database will be stored: " RESET);
				scanf("%49s", f_name);

				ret = save_DB(HT, f_name);

				if (ret == SUCCESS)
					printf(GREEN "INFO: Database Store Successful.\n" RESET);

				break;
			}

			default:
				printf(RED "ERROR: Invalid Choice. Please enter a number between 1 to 5.\n" RESET);
		}

		printf(CYAN "INPUT: Do you want to Continue? [y / Y]: " RESET);
		scanf(" %c", &choice);

	} while(choice == 'y' || choice == 'Y');

	return SUCCESS;
}