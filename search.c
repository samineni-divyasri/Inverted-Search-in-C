#include "search.h"
Word *create_indexlist(FILE *index_file, Word *index_list)
{
	char word[WORD_SIZE];
	char filename[FILE_SIZE];
	int file_count;
	int word_count;
	while(fscanf(index_file, "%49s %d", word, &file_count)==2)
	{
		Word *new_word=malloc(sizeof(Word));
		if(new_word==NULL)
			return index_list;
		strcpy(new_word->word, word);
		new_word->file_count=file_count;
		new_word->file_link=NULL;
		new_word->link=NULL;
		File *prev_file=NULL;
		for(int i=0;i<file_count;i++)
		{
			if(fscanf(index_file, "%99s %d",filename, &word_count)!=2)
			{
				free(new_word);
				return index_list;
			}
			File *new_file=malloc(sizeof(File));
			if(new_file==NULL)
			{
				free(new_word);
				return index_list;
			}
			strcpy(new_file->filename, filename);
			new_file->word_count=word_count;
			new_file->link=NULL;
			if(new_word->file_link==NULL)
				new_word->file_link=new_file;
			else
				prev_file->link=new_file;
			prev_file=new_file;
		}
		/*Append word to the index list*/
		if(index_list==NULL)
		{
			index_list=new_word;
		}
		else
		{
			Word *temp=index_list;
			while(temp->link!=NULL)
				temp=temp->link;
			temp->link=new_word;
		}
	}
	return index_list;
}
Search *search_word(char *word, Word *index_list, Search *output_list)
{
	Word *wtemp=index_list;
	/*Find the word in the sorted index list*/
	while(wtemp!=NULL && strcmp(wtemp->word,word)<0)
		wtemp=wtemp->link;
	/*Word not found*/
	if(wtemp==NULL|| strcmp(wtemp->word,word)!=0)
		return output_list;
	/*Visit every file containing this word*/
	File *ftemp=wtemp->file_link;
	while(ftemp!=NULL)
	{
		Search *stemp=output_list;
		/*chcek whether this file is already in the results*/
		while(stemp!=NULL && strcmp(stemp->filename, ftemp->filename)!=0)
		{
			stemp=stemp->link;
		}
		if(stemp!=NULL)
		{
			/*File already exists: increase its match count*/
			stemp->count++;
		}
		else
		{
			/*Add this file to the result list*/
			Search *new_search = malloc(sizeof(Search));
			if(new_search==NULL)
				return output_list;
			strcpy(new_search->filename, ftemp->filename);
			new_search->count=1;
			new_search->link=NULL;
			if(output_list==NULL)
			{
				output_list=new_search;
			}
			else
			{
				Search *last=output_list;
				while(last->link!=NULL)
					last=last->link;
				last->link=new_search;
			}
		}
		ftemp=ftemp->link;
	}
	return output_list;
}
char *input_from_user(void)
{
	static char input[1000];
	printf("Enter the word(s) to search: ");
	if(fgets(input, sizeof(input), stdin)==NULL)
		return NULL;
	input[strcspn(input,"\n")]='\0';
	return input;
}
char *string_token(char *input_string)
{
	static char *ptr;
	static char token[WORD_SIZE];
	int i=0;
	if(input_string!=NULL)
		ptr=input_string;
	if(ptr==NULL)
		return NULL;
	/*skip non-alphabetic characters*/
	while(*ptr && !isalpha((unsigned char)*ptr))
		ptr++;
	if(*ptr=='\0')
	{
		ptr=NULL;
		return NULL;
	}
	/*Extract one word*/
	while(*ptr && isalpha((unsigned char)*ptr))
	{
		if(i<WORD_SIZE-1)
			token[i++]=tolower((unsigned char)*ptr);
		ptr++;
	}
	token[i]='\0';
	return token;
}
void display_output(Search *output_list)
{
	if(output_list==NULL)
	{
		printf("No matching files found.\n");
		return ;
	}
	/*Sort results by match count in descending order*/
	for(Search *i=output_list;i!=NULL;i=i->link)
	{
		for(Search *j=i->link;j!=NULL;j=j->link)
		{
			if(j->count>i->count)
			{
				int temp_count=i->count;
				i->count=j->count;
				j->count=temp_count;

				char temp_filename[FILE_SIZE];
				strcpy(temp_filename, i->filename);
				strcpy(i->filename, j->filename);
				strcpy(j->filename, temp_filename);
			}
		}
	}
	printf("\n Search Results:\n");
	printf("------------------------------------\n");

	Search *temp=output_list;
	int rank=1;
	while(temp!=NULL)
	{
		printf("%d. %s - %d matching word(s)\n",rank, temp->filename,
				temp->count);
		rank++;
		temp=temp->link;
	}
}
void free_indexlist(Word *index_list)
{
	while(index_list!=NULL)
	{
		Word *word_temp=index_list;
		File *file_temp=word_temp->file_link;
		while(file_temp!=NULL)
		{
			File *file_to_free=file_temp;
			file_temp=file_temp->link;
			free(file_to_free);
		}
		index_list=index_list->link;
		free(word_temp);
	}
}
void free_outputlist(Search *output_list)
{
	while(output_list!=NULL)
	{
		Search *temp=output_list;
		output_list=output_list->link;
		free(temp);
	}
}
