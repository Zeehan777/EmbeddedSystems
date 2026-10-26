#include "inverted_index.h"

int insert_at_last_file(file_node_t **head, char *f_name)
{
	file_node_t *new = malloc(sizeof(file_node_t));

	if(new == NULL)
		return FAILURE;

	strncpy(new->f_name, f_name, NAMELENGTH - 1);
	new->f_name[NAMELENGTH - 1] = '\0';
	new->link = NULL;

	if(*head == NULL)
	{
		*head = new;
		return SUCCESS;
	}

	file_node_t *temp = *head;

	while(temp->link != NULL)
		temp = temp->link;

	temp->link = new;

	return SUCCESS;
}

int insert_at_last_main(main_node_t **head, char *word, char *f_name)
{
	main_node_t *new = malloc(sizeof(main_node_t));
	main_node_t *temp;
	main_node_t *prev;

	if(new == NULL)
		return FAILURE;

	strncpy(new->word, word, NAMELENGTH - 1);
	new->word[NAMELENGTH - 1] = '\0';

	new->link = NULL;
	new->sub_link = create_sub_node(f_name);

	if(new->sub_link == NULL)
	{
		free(new);
		return FAILURE;
	}

	new->f_count = 1;

	if(*head == NULL)
	{
		*head = new;
		return SUCCESS;
	}

	if(strcmp(new->word, (*head)->word) < 0)
	{
		new->link = *head;
		*head = new;
		return SUCCESS;
	}

	prev = *head;
	temp = (*head)->link;

	while(temp != NULL && strcmp(temp->word, new->word) < 0)
	{
		prev = temp;
		temp = temp->link;
	}

	new->link = temp;
	prev->link = new;

	return SUCCESS;
}

sub_node_t *create_sub_node(char *f_name)
{
	sub_node_t *new = malloc(sizeof(sub_node_t));

	if(new == NULL)
		return NULL;

	strncpy(new->f_name, f_name, NAMELENGTH - 1);
	new->f_name[NAMELENGTH - 1] = '\0';

	new->w_count = 1;
	new->link = NULL;

	return new;
}

int update_link_table(main_node_t **head, char *word, char *f_name)
{
	main_node_t *temp1 = *head;

	while(temp1 != NULL)
	{
		if(strncmp(temp1->word, word, NAMELENGTH) == 0)
		{
			sub_node_t *new = create_sub_node(f_name);

			if(new == NULL)
				return FAILURE;

			sub_node_t *temp2 = temp1->sub_link;

			if(temp2 == NULL)
			{
				temp1->sub_link = new;
			}
			else
			{
				while(temp2->link != NULL)
					temp2 = temp2->link;

				temp2->link = new;
			}

			temp1->f_count++;

			return SUCCESS;
		}

		temp1 = temp1->link;
	}

	return FAILURE;
}

int update_word_count(main_node_t **head, char *word, char *f_name)
{
	main_node_t *temp1 = *head;

	while(temp1 != NULL)
	{
		if(strncmp(temp1->word, word, NAMELENGTH) == 0)
		{
			sub_node_t *temp2 = temp1->sub_link;

			while(temp2 != NULL)
			{
				if(strncmp(temp2->f_name, f_name, NAMELENGTH) == 0)
				{
					temp2->w_count++;
					return SUCCESS;
				}

				temp2 = temp2->link;
			}
		}

		temp1 = temp1->link;
	}

	return FAILURE;
}