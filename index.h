#ifndef INDEX_H
#define INDEX_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define WORD_SIZE 50
#define FILE_SIZE 100

typedef struct file_node
{
	char filename[FILE_SIZE];
	int word_count;
	struct file_node *link;
}File;

typedef struct word_node
{
	char word[WORD_SIZE];
	int file_count;
	File *file_link;
	struct word_node *link;
}Word;

Word *store_word(char *word, char *filename, Word *word_list);
void create_database(FILE *filelist);
Word *read_datafile(FILE *file, Word *word_list, char *filename);
void write_databasefile(Word *word_list, FILE *databasefile);
void display_database(Word *word_list);
#endif
