#ifndef SEARCH_H
#define SEARCH_H

#include "index.h"
typedef struct search_node
{
	char filename[FILE_SIZE];
	int count;
	struct search_node *link;
}Search;
Word *create_indexlist(FILE *index_file, Word *index_list);
char *input_from_user(void);
char *string_token(char *input_string);
Search *search_word(char *word, Word *index_list, Search *output_list);
void display_output(Search *output_list);
void free_indexlist(Word *index_list);
void free_outputlist(Search *output_list);
#endif
