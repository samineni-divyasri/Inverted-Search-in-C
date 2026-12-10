
/*
 * Project Name : Inverted Search
 * Author       : S. Divyasri
 *
 * Working:
 * This project implements an inverted search system that
 * reads multiple text files and creates a database of words
 * along with the files in which they appear.
 *
 * It helps in searching for a particular word and identifying
 * the files containing that word using the created database.
 */

#include "index.h"

int main(int argc, char *argv[])
{
	FILE *filelist;
	if(argc!=2)
	{
		printf("Usage: %s <filelist>\n",argv[0]);
		return 1;
	}
	filelist=fopen(argv[1],"r");
	if(filelist==NULL)
	{
		printf("Error: Unable to open file list\n");
		return 1;
	}
	create_database(filelist);
	fclose(filelist);
	return 0;
}
