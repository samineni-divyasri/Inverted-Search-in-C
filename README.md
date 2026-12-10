# Inverted Search

## Overview

**Inverted Search** is a file-indexing application developed using C programming. It reads words from multiple text files and creates an inverted database that records the files in which each word appears along with its occurrence count.

Instead of searching through every file individually, the application uses an inverted index to locate the files containing a particular word efficiently.

The project uses a **hash table** to organize words and **linked lists** to maintain file names and word occurrence counts.

## Features

- **Database Creation:** Reads multiple text files and creates an inverted index.
- **Word Indexing:** Stores unique words in a hash table.
- **File Tracking:** Maintains the names of files containing each word.
- **Occurrence Counting:** Tracks how many times a word appears in each file.
- **Search Operation:** Searches for a word and displays the files in which it occurs.
- **Database Display:** Displays the indexed words, associated files, and occurrence counts.
- **Database Update:** Updates the database using additional file data.
- **Database Save:** Saves the database information for later use.

## Technologies and Concepts Used

- C Programming
- Data Structures
- Hash Tables
- Singly Linked Lists
- Pointers
- Dynamic Memory Allocation
- File Handling
- String Handling
- Structures
- Functions

## Project Structure

```text
Inverted-Search/
│
├── main.c
├── index.h
├── create_database.c
├── display_database.c
├── search_database.c
├── update_database.c
├── save_database.c
├── README.md
└── .gitignore
```

*Update the filenames according to your actual source files.*

## Compilation

Compile the C source files using GCC:

```bash
gcc *.c -o inverted_search
```

## Execution

The program accepts a file list as a command-line argument.

**Syntax:**

```bash
./inverted_search <filelist>
```

**Example:**

```bash
./inverted_search filelist.txt
```

The file list contains the names or paths of the text files that need to be indexed.

**Example filelist.txt:**

```text
file1.txt
file2.txt
file3.txt
```

The program reads the file list and starts the database creation process.

## Working Principle

1. The program accepts a file list through command-line arguments.
2. It opens the file list and reads the names of the input text files.
3. It reads the contents of the input files and extracts individual words.
4. Each word is assigned to a suitable hash table index.
5. The hash table stores unique words, while linked lists maintain the corresponding file names and occurrence counts.
6. When a search operation is performed, the hash table helps locate the required word and its associated file information.
7. The database can also be displayed, updated, and saved.

## Concepts Learned

- Implementation of hash tables for efficient word indexing.
- Using linked lists to manage dynamically growing data.
- Dynamic memory allocation using pointers.
- File handling and processing multiple input files.
- Designing database operations using C structures and functions.
- Understanding the working principle of an inverted index.

## Applications

- Search engines
- Document indexing systems
- Text search applications
- File management systems
- Information retrieval systems

## Author

**S. Divyasri**