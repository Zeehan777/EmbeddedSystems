#include "inverted_index.h"

int display_DB(main_node_t **head)
{
	int i = 0;
	int flag = 0;

	while(i < SIZE)
	{
		if(head[i] != NULL)
		{
			display_words(head[i], i);
			flag = 1;
		}

		i++;
	}

	if(flag == 0)
		return FAILURE;

	return SUCCESS;
}

void display_words(main_node_t *temp1, int index)
{
	while(temp1 != NULL)
	{
		printf(PURPLE "[%d]\t" RESET, index);
		printf(GREEN "[%-10s]\t" RESET, temp1->word);
		printf(PURPLE "%d" RESET " File(s) :\t", temp1->f_count);

		display_files(temp1->sub_link);

		printf("-> NULL\n");

		temp1 = temp1->link;
	}
}

void display_files(sub_node_t *temp2)
{
	while(temp2 != NULL)
	{
		printf("File :" GREEN " %s\t" RESET, temp2->f_name);
		printf(PURPLE "%d" RESET " time(s)\t", temp2->w_count);

		temp2 = temp2->link;

		if(temp2 != NULL)
			printf(":\t");
	}
}