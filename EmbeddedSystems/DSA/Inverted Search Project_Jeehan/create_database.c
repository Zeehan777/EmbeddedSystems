#include "inverted_index.h"

int create_DB(file_node_t *file_head, main_node_t **head)
{
	while(file_head != NULL)
	{
		read_datafile(head, file_head->f_name);

		printf(WHITE "INFO: Database creation for the File %s Successful.\n" RESET, file_head->f_name);

		file_head = file_head->link;
	}

	return SUCCESS;
}

void read_datafile(main_node_t **head, char *f_name)
{
	FILE *fptr = fopen(f_name, "r");
	char buffer[BUFF_SIZE];
	char word[NAMELENGTH];
	int ch;
	int i;

	if(fptr == NULL)
		return;

	i = 0;

	while((ch = fgetc(fptr)) != EOF)
	{
		if(isalpha((unsigned char)ch) || isdigit((unsigned char)ch))
		{
			if(i < NAMELENGTH - 1)
				word[i++] = (char)ch;
		}
		else
		{
			if(i > 0)
			{
				word[i] = '\0';

				strncpy(buffer, word, BUFF_SIZE - 1);
				buffer[BUFF_SIZE - 1] = '\0';

				int key = get_key(buffer[0]);

				if(check_word(buffer, head[key]) == FAILURE)
				{
					if(insert_at_last_main(&head[key], buffer, f_name) == FAILURE)
					{
						printf(RED "ERROR: Unable to add the Word \"%s\" in the Database.\n" RESET, buffer);
						fclose(fptr);
						return;
					}
				}
				else
				{
					if(check_file(f_name, buffer, head[key]) == FAILURE)
					{
						if(update_link_table(&head[key], buffer, f_name) == FAILURE)
						{
							fclose(fptr);
							return;
						}
					}
					else
					{
						if(update_word_count(&head[key], buffer, f_name) == FAILURE)
						{
							fclose(fptr);
							return;
						}
					}
				}

				i = 0;
			}
		}
	}

	if(i > 0)
	{
		word[i] = '\0';

		strncpy(buffer, word, BUFF_SIZE - 1);
		buffer[BUFF_SIZE - 1] = '\0';

		int key = get_key(buffer[0]);

		if(check_word(buffer, head[key]) == FAILURE)
		{
			insert_at_last_main(&head[key], buffer, f_name);
		}
		else if(check_file(f_name, buffer, head[key]) == FAILURE)
		{
			update_link_table(&head[key], buffer, f_name);
		}
		else
		{
			update_word_count(&head[key], buffer, f_name);
		}
	}

	fclose(fptr);
}