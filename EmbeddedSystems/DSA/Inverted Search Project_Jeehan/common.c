#include "inverted_index.h"

void validate_n_store_filenames(file_node_t **files_h, char *filenames[])
{
	int i = 1;
	int ret;

	while(filenames[i] != NULL)
	{
		ret = IsFileValid(filenames[i]);

		if(ret == SUCCESS)
		{
			ret = IsFileDuplicate(filenames[i], files_h);

			if(ret == FAILURE)
			{
				ret = store_filenames_to_list(filenames[i], files_h);

				if(ret == SUCCESS)
					printf(WHITE "INFO: The File %s is added to the List Successfully.\n" RESET, filenames[i]);
			}
		}

		i++;
	}

	if(*files_h == NULL)
	{
		printf(RED "ERROR: There is no Valid File passed as Input.\n" YELLOW "INFO: Please enter names of Valid Files only.\n" RESET);
		exit(0);
	}
}

int IsFileValid(char *filename)
{
	FILE *fptr = fopen(filename, "r");
	long pos;

	if(fptr == NULL)
	{
		printf(RED "ERROR: The File %s is not present.\n" YELLOW "INFO: So, this File cannot be added into the Database.\n" RESET, filename);
		return NOT_PRESENT;
	}

	fseek(fptr, 0L, SEEK_END);
	pos = ftell(fptr);

	if(pos == 0)
	{
		fclose(fptr);
		printf(RED "ERROR: The File %s is an Empty File.\n" YELLOW "INFO: So, this File cannot be added into the Database.\n" RESET, filename);
		return FILE_EMPTY;
	}

	fclose(fptr);

	return SUCCESS;
}

int IsFileDuplicate(char *filename, file_node_t **head)
{
	file_node_t *temp = *head;

	while(temp != NULL)
	{
		if(strncmp(filename, temp->f_name, NAMELENGTH) == 0)
		{
			printf(RED "ERROR: The File %s is repeated.\n" YELLOW "INFO: So, this File cannot be added into the Database.\n" RESET, filename);
			return REPEATED;
		}

		temp = temp->link;
	}

	return FAILURE;
}

int store_filenames_to_list(char *f_name, file_node_t **head)
{
	if(insert_at_last_file(head, f_name) == FAILURE)
	{
		printf(RED "ERROR: Unable to add the File %s into the File List.\n" RESET, f_name);
		return FAILURE;
	}

	return SUCCESS;
}

int get_key(char f_char)
{
	if(isalpha((unsigned char)f_char))
	{
		f_char = (char)toupper((unsigned char)f_char);
		return f_char % 65;
	}
	else if(isdigit((unsigned char)f_char))
	{
		return 26;
	}

	return 27;
}

int check_word(char *word, main_node_t *head)
{
	while(head != NULL)
	{
		if(strncmp(head->word, word, NAMELENGTH) == 0)
			return REPEATED;

		head = head->link;
	}

	return FAILURE;
}

int check_file(char *f_name, char *word, main_node_t *head)
{
	while(head != NULL)
	{
		if(strncmp(head->word, word, NAMELENGTH) == 0)
		{
			sub_node_t *temp = head->sub_link;

			while(temp != NULL)
			{
				if(strncmp(temp->f_name, f_name, NAMELENGTH) == 0)
					return REPEATED;

				temp = temp->link;
			}
		}

		head = head->link;
	}

	return FAILURE;
}