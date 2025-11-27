// --------------------------------------------------
// -*- C -*- Compatibility Header
//
// Copyright (C) 2023 Developer Jarvis (Pen Name)
//
// This file is part of the [Project Name] Library. This library is free
// software; you can redistribute it and/or modify it under the
// terms of the GNU General Public License as published by the
// Free Software Foundation; either version 3, or (at your option)
// any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.
//
// SPDX-License-Identifier: GPL-3.0-or-later
//
// text_analyzer - Count words, characters, spaces in a string or a file
//		Concepts: strings, loops, optionally file I/O, \
//		string manipulation (splitting by spaces or punctuation), \
//		regular expressions (for advanced text parsing), \
//		data structures like arrays or hashmaps (for frequency counting)
//
// Author: Developer Jarvis (Pen Name)
// Contact: https://github.com/DeveloperJarvis
//
// --------------------------------------------------

// Future Work:
// Advanced Text Parsing:
// 	Regular expressions could be introduced for more sophisticated word
// 	tokenization, especially in the presence of punctuation
// Testing:
// 	Unit tests should be written to validate the correctness of word counting,
// 	character counting, space counting and frequency counting

// --------------------------------------------------
// Header files
// --------------------------------------------------
#include <stdio.h>
// #include <string.h>		// commented as self implemented strcmp as compare_stings()
// also implemented memcmp as compare_strings_with_len()
// also implemented strlen as stinglen()
// also implemented strcpy as stringcpy()
// also implemented strncpy as stringncpy()
#include <stdbool.h> // for bool datatype
#include <stddef.h>	 // for size_t datatype
#include <stdlib.h>	 // for free(), malloc()

// project header file
#include "text_analyzer.h"

#if defined(_MSC_VER)
#define FOPEN(fptr, filename, mode) fopen_s(fptr, filename, mode)
#else
#define FOPEN(fptr, filename, mode) (fptr = fopen(filename, mode))
#endif

// Main function
// --------------------------------------------------
int main(int argc, char *argv[])
{
	if (argc != 2)
	{
		printf("Invalid input\n");
		display_help(argv[0]);
	}
	if (argc == 2)
	{
		char *response = NULL;
		if (compare_strings(argv[1], "-h") == 0 || compare_strings(argv[1], "--help") == 0)
			display_help(argv[0]);
		else if (compare_strings(argv[1], "-v") == 0 || compare_strings(argv[1], "--version") == 0)
			display_version(argv[0]);
		// if (compare_strings(argv[1], "-h") == 0 || compare_strings(argv[1], "--help") == 0)
		// if (compare_strings(argv[1], "-h") == 0 || compare_strings(argv[1], "--help") == 0)
		else if (is_file(argv[1]))
		{
			response = read_file_input(argv[1]);
		}
		else
		{
			response = read_string_input(argv[1]);
		}
		// if (response == NULL)
		// {
		// 	printf("Error read input.\n");
		// 	return 1;
		// }
		if (response)
		{
			// Analyze text and display the response
			analyze_display(response);
			free(response);
		}
	}
	return 0;
}
// --------------------------------------------------
// Helper function
// --------------------------------------------------
// display help
void display_help(const char *s)
{
	printf("Usage: %s [options] \"<text in quotes>\".\n", s);
	printf(" -h --help		display help\n");
	printf(" -v --version		display version\n");
}

// display version
void display_version(const char *s)
{
	printf("%s version: 1.0.0\n", s);
}

// displays analyzed results
void display_result(int word_count, int character_count, int space_count)
{
	printf("Text Analysis:\n");
	printf("Word count: %d\n", word_count);
	printf("Character count: %d\n", character_count);
	printf("Space count: %d\n", space_count);
}

// Accepts direct string input from user
char *read_string_input(const char *s)
{
	size_t len = stringlen(s) + 1;
	char *response = (char *)malloc(len);

	stringncpy(response, s, len);

	return response;
}

// Reads input text from a file
// It should read the contents of a file and pass it to the analysis functions
char *read_file_input(const char *filename)
{
	FILE *fptr;
	FOPEN(fptr, filename, "r");
	if (fptr == NULL)
	{
		printf("Error opening file.\n");
		return NULL;
	}

	fseek(fptr, 0, SEEK_END);	 // Move to the end of the file
	long filesize = ftell(fptr); // Get the current file pointer position (which is filesize)
	fseek(fptr, 0, SEEK_SET);	 // Move the file pointer back to the beginning

	if (filesize <= 0)
	{
		printf("Error determining file size\n");
		fclose(fptr);
		return NULL; // Empty file or error fetching filesize, close the file before exiting
	}

	// Allocate memory: +1 for NULL character
	char *buffer = (char *)malloc(filesize);
	if (buffer == NULL)
	{
		printf("Memory allocation failed\n");
		fclose(fptr);
		return NULL; // Memory allocation failed
	}

	size_t read_size = fread(buffer, 1, filesize, fptr);
	if (read_size != filesize)
	{
		printf("Error: Could not read the entire file\n");
	}
	buffer[read_size] = '\0'; // Null terminate the buffer

	fclose(fptr);
	return buffer; // caller MUST free()
}

// analyze the text and display response
void analyze_display(const char *s)
{
	int word_count = count_words(s);
	int character_count = count_characters(s);
	int space_count = count_spaces(s);

	display_result(word_count, character_count, space_count);
	word_frequency_count(s);
}

// Counts the number of words in the given text string
int count_words(const char *s)
{
	int count = 0;
	bool in_word = false;

	while (*s != '\0')
	{
		if (isalphabet((unsigned char)*s))
		{
			if (!in_word) // entering a new word
				count++;
			in_word = true;
		}
		else
			in_word = false;
		s++;
	}
	return count;
}

// Counts the total number of characters, including spaces and punctuation
int count_characters(const char *s)
{
	int count = 0;
	while (*s != '\0')
	{
		count++; // counts everything except NULL terminator
		s++;
	}
	return count;
}

// Counts the number of space characters between text
int count_spaces(const char *s)
{
	int count = 0;
	while (*s != '\0')
	{
		if (is_space((unsigned char)*s) && ischar((unsigned char)*(s - 1)) && ischar((unsigned char)*(s + 1)))
			count++;
		s++;
	}
	return count;
}

// Counts and displays the frequency of each world (if enabled)
// It should store words in a data structure (like a hashmap) and count their occurences
void word_frequency_count(const char *s)
{
	HashMap map;
	hashmap_init(&map);

	char word[128]; // temporary buffer
	int index = 0;

	while (*s != '\0')
	{
		if (isalphabet((unsigned char)*s))
		{
			word[index++] = *s;
		}
		else if (index > 0)
		{
			word[index] = '\0';
			hashmap_insert(&map, word);
			index = 0;
		}
		s++;
	}

	// if last character ended in a word
	if (index > 0)
	{
		word[index] = '\0';
		hashmap_insert(&map, word);
	}

	hashmap_print(&map);
	hashmap_free(&map);
}

// check whether s is file or not
bool is_file(char *s)
{
	if (ends_with(s, ".c") || ends_with(s, ".txt"))
	{
		FILE *fptr;
		FOPEN(fptr, s, "r");
		if (fptr != NULL)
		{
			fclose(fptr);
			return true;
		}
	}
	return false;
}

bool ends_with(char *s, char *suffix)
{
	// Note: strlen or stringlen traverse the string; for very long strings, \
	// 	caching length may improve performance
	size_t l0 = stringlen(s);	   // string length
	size_t l1 = stringlen(suffix); // length of suffix needed to check
	if (l0 < l1)
		return false;
	return compare_strings_with_len(s + (l0 - l1), suffix, l1) == 0;
}

// That checks for printable ASCII characters
bool ischar(char ch)
{
	// Check if the character is a printable ASCII character (32 to 126 inclusive)
	return (ch >= 32 && ch <= 126);
}

// Checks if character is space
bool is_space(char ch)
{
	// Check if character is space in ASCII (32)
	return ch == 32;
}

// Checks if character is whitespace
bool iswhitespace(char ch)
{
	// Checks if character is whitespace ASCII, space: ASCII 32 SPACE,
	// tab or horizontal tab: ASCII 9 '\t' HT, new line: ASCII 10 '\n' LF,
	// vertical tab: ASCII 11 '\v' VT, form feed: ASCII 12 '\f' FF,
	// carrige ret: ASCII 13 '\r' CR
	return (ch == 32 || ch == 9 || ch == 10 || ch == 11 || ch == 12 || ch == 13);
}

// Checks if character is alphabet or not
bool isalphabet(char ch)
{
	// Checks if alphabet ASCII, A: ASCII 65 ... Z: ASCII 90, a: ASCII 97 ... z: ASCII 122
	return ((ch >= 65 && ch <= 90) || (ch >= 97 && ch <= 122));
}

// Implementation of strcmp
int compare_strings(const char *s1, const char *s2)
{
	while (*s1 && (*s1 == *s2))
	{
		s1++; // similar to iterating over string
		s2++; // same
	}
	// This is comparing the values of the characters not the pointers
	return (unsigned char)*s1 - (unsigned char)*s2;
}

// Implementation of memcmp
int compare_strings_with_len(const void *ptr1, const void *ptr2, size_t len)
{
	// it casts the pointer itself to point to unsigned char making p1 pointer to unsigned char
	const unsigned char *p1 = (const unsigned char *)ptr1;
	const unsigned char *p2 = (const unsigned char *)ptr2;

	for (size_t i = 0; i < len; i++)
	{
		if (p1[i] != p2[i])
			return p1[i] - p2[i];
	}
	return 0;
}

// Implementation of strlen
size_t stringlen(const char *s)
{
	size_t len = 0;
	while (*s)
	{
		len++;
		s++; // pointer iteration
	}
	return len;
}

// Implementation of strcpy
char *stringcpy(char *dest, const char *src)
{
	char *original_dest = dest; // Saving starting address of the dest for return
	// Loop through each character in the source string and copy it to the dest
	while (*src != '\0')
	{
		*dest = *src;
		dest++;
		src++;
	}
	*dest = '\0';		  // Null-terminate the destination string
	return original_dest; // Return the starting address of dest
}

// Implementation of strncpy
char *stringncpy(char *dest, const char *src, size_t n)
{
	char *original_dest = dest; // Saving starting address of the dest for return
	// Copy up to n characters from src to dest
	while (n > 0 && *src != '\0')
	{
		*dest = *src;
		dest++;
		src++;
		n--;
	}
	// If the source is shorter than n, pad rest of dest with null characters
	while (n > 0)
	{
		*dest = '\0';
		dest++;
		n--;
	}
	return original_dest; // Return the starting address of dest
}

// Implementation of strdup
char *string_duplicate(const char *s)
{
	// Check if input string is NULL
	if (s == NULL)
	{
		return NULL;
	}

	size_t len = stringlen(s) + 1;
	char *copy = (char *)malloc(len);

	// If memory allocation fails
	if (copy == NULL)
	{
		return NULL;
	}

	// Copy string into the new memory
	stringcpy(copy, s);

	return copy;
}

// ------------------------------------------------------------
// HASHING
// ------------------------------------------------------------
// Hash function
unsigned int hash_function(const char *s)
{
	unsigned int hash = 0;
	while (*s)
	{
		hash = hash * 31 + (unsigned char)*s;
		s++;
	}
	return hash % TABLE_SIZE;
}

// Initialize HashMap
void hashmap_init(HashMap *map)
{
	for (int i = 0; i < TABLE_SIZE; i++)
		map->table[i] = NULL;
}

// Insert or Increment Word
void hashmap_insert(HashMap *map, const char *word)
{
	unsigned int index = hash_function(word);
	HashNode *node = map->table[index];

	// search existing node
	while (node != NULL)
	{
		if (compare_strings(node->word, word) == 0)
		{
			node->count++; // increment count
			return;
		}
		node = node->next;
	}

	// word not found -> create new node
	HashNode *new_node = (HashNode *)malloc(sizeof(HashNode));
	new_node->word = string_duplicate(word);
	new_node->count = 1;
	new_node->next = map->table[index];

	map->table[index] = new_node;
}

// Print Frequency Table
void hashmap_print(HashMap *map)
{
	for (int i = 0; i < TABLE_SIZE; i++)
	{
		HashNode *node = map->table[i];
		while (node != NULL)
		{
			printf("%s : %d\n", node->word, node->count);
			node = node->next;
		}
	}
}

// Free HashMap
void hashmap_free(HashMap *map)
{
	for (int i = 0; i < TABLE_SIZE; i++)
	{
		HashNode *node = map->table[i];
		while (node != NULL)
		{
			HashNode *tmp = node;
			node = node->next;
			free(tmp->word);
			free(tmp);
		}
	}
}
