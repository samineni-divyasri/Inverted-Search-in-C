#include "index.h"

Word *store_word(char *word, char *filename, Word *word_list)
{
	Word *temp=word_list;
	Word *prev=NULL;
	/*Find the word in sorted order*/
	while(temp!=NULL &&strcmp(temp->word,word)<0)
	{
		prev=temp;
		temp=temp->link;
	}
	/*Word already exists*/
	if(temp!=NULL &&strcmp(temp->word,word)==0)
	{
		File *f=temp->file_link;
		/*check whether filename already exists*/
		while(f!=NULL)
		{
			if(strcmp(f->filename, filename)==0)
			{
				f->word_count++;
				return word_list;
			}
			f=f->link;
		}
		/*Add new filename to existing word*/
		File *new_file=malloc(sizeof(File));
		if(new_file==NULL)
			return word_list;
		strcpy(new_file->filename, filename);
		new_file->word_count=1;
		new_file->link=temp->file_link;
		temp->file_link=new_file;
		temp->file_count++;
		return word_list;
	}
	/*Create a new word node*/
	Word *new_word=malloc(sizeof(Word));
	if(new_word==NULL)
		return word_list;
	strcpy(new_word->word, word);
	new_word->file_count=1;
	new_word->link=temp;

	/*Create first file node*/
	File *new_file=malloc(sizeof(File));
	if(new_file==NULL)
	{
		free(new_word);
		return word_list;
	}
	strcpy(new_file->filename, filename);
	new_file->word_count=1;
	new_file->link=NULL;
	new_word->file_link=new_file;
	/*Insert at beginning or after previous node*/
	if(prev==NULL)
		word_list=new_word;
	else 
		prev->link=new_word;
	return word_list;
}

Word *read_datafile(FILE *file, Word *word_list, char *filename)
{
	char word[WORD_SIZE];
	int ch;
	int i=0;
	while((ch=fgetc(file))!=EOF)
	{
		if(isalpha(ch))
		{
			if(i<WORD_SIZE-1)
			{
				word[i++]=tolower(ch);
			}
		}
		else
		{
			if(i>0)
			{
				word[i]='\0';
				word_list=store_word(word, filename, word_list);
				i=0;
			}
		}
	}
	/*process the final word if file ends with a letter*/
	if(i>0)
	{
		word[i]='\0';
		word_list=store_word(word, filename, word_list);
	}
	return word_list;
}
void create_database(FILE *filelist)
{
	Word *word_list=NULL;
	char filename[FILE_SIZE];
	while(fscanf(filelist, "%99s", filename)==1)
	{
		FILE *datafile=fopen(filename, "r");
		if(datafile==NULL)
		{
			printf("Error: Unable to open %s\n", filename);
			continue;
		}
		word_list=read_datafile(datafile, word_list, filename);
		fclose(datafile);
	}
	FILE *databasefile=fopen("Database.txt","w");
	if(databasefile==NULL)
	{
		printf("Error: Unable to create Databse.txt\n");
		return;
	}
	write_databasefile(word_list, databasefile);
	fclose(databasefile);
	printf("Database created successfully.\n");
}

void write_databasefile(Word *word_list, FILE *databasefile)
{
	Word *wtemp=word_list;
	while(wtemp!=NULL)
	{
		fprintf(databasefile, "%s %d", wtemp->word, wtemp->file_count);
		File *ftemp=wtemp->file_link;
		while(ftemp!=NULL)
		{
			fprintf(databasefile," %s %d",ftemp->filename, ftemp->word_count);
			ftemp=ftemp->link;
		}
		fprintf(databasefile,"\n");
	       wtemp=wtemp->link;
	}
}
void display_database(Word *word_list)
{
	Word *wtemp=word_list;
	printf("\n%-15s %-10s %-15s %-10s\n","WORD","FILE COUNT","FILENAME","WORD COUNT");
	while(wtemp!=NULL)
	{
		File *ftemp=wtemp->file_link;
		while(ftemp!=NULL)
		{
			printf("%-15s %-10d %-15s %-10d\n",
					wtemp->word,
				       	wtemp->file_count, 
					ftemp->filename, 
					ftemp->word_count);
			ftemp=ftemp->link;
		}
		wtemp=wtemp->link;
	}
}

