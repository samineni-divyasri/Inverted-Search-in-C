#include "search.h"

int main(void)
{
	FILE *databasefile;
	Word *index_list=NULL;
	Search *output_list=NULL;

	/*Open the saved database*/
	databasefile=fopen("Database.txt","r");
	if(databasefile==NULL)
	{
		printf("Error: Database.txt not found. Create the database first. \n");
		return 1;
	}

	/*Load database into memory*/
	index_list=create_indexlist(databasefile, index_list);
	fclose(databasefile);

	/*Get search query from user*/
	char *input=input_from_user();

	if(input==NULL)
	{
		printf("Error reading input.\n");
		return 1;
	}
	/*Toeknize query and search each word*/
	char *token=string_token(input);
	while(token!=NULL)
	{
		output_list=search_word(token, index_list, output_list);
		token=string_token(NULL);
	}
	/*Display ranked results*/
	display_output(output_list);
	free_outputlist(output_list);
	free_indexlist(index_list);
	return 0;
}
