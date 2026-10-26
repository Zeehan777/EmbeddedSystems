#include "inverted_index.h"

int search_DB(main_node_t **head, char *word)
{
	int index = get_key(word[0]);
	main_node_t *temp = head[index];

	while(temp != NULL)
	{
		if(strncmp(temp->word, word, NAMELENGTH) == 0)
		{
			printf(GREEN "INFO: Word" BLUE " \"%s\"" GREEN " is found in the Database and is present in" BLUE " %d" GREEN " File(s).\n" RESET, word, temp->f_count);

			display_files(temp->sub_link);
			printf("\n");

			return SUCCESS;
		}

		temp = temp->link;
	}

	printf(RED "ERROR: Word" YELLOW " \"%s\"" RED " is not present in the Database.\n" RESET, word);

	return FAILURE;
}