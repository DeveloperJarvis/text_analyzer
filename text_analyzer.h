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

// --------------------------------------------------
// Forward function declaration/ prototypes
// --------------------------------------------------
// #pragma once is simpler but not guaranteed portable to all compilers (old may not support)
// In C, Header guards prevent a header file from being included multiple times in a single compilation unit
#ifndef TEXT_ANALYZER_H
#define TEXT_ANALYZER_H
// display functions
void display_help(const char *s);
void display_version(const char *s);
void display_result(int word_count, int character_count, int space_count);

// read functions
char *read_string_input(const char *s);
char *read_file_input(const char *filename);

// helper functions
void analyze_display(const char *s);
int count_words(const char *s);
int count_characters(const char *s);
int count_spaces(const char *s);
void word_frequency_count(const char *s);

bool is_file(char *s);
bool ends_with(char *s, char *suffix);
bool ischar(char ch);
bool is_space(char ch);
bool iswhitespace(char ch);
bool isalphabet(char ch);

// Self-contained replacements for standard C functions
int compare_strings(const char *s1, const char *s2); // implementation of strcmp
int compare_strings_with_len(const void *ptr1,
							 const void *ptr2,
							 size_t len);				 // implementation of memcmp
size_t stringlen(const char *s);						 // implementaiton of strlen
char *stringcpy(char *dest, const char *src);			 // implementation of strcpy
char *stringncpy(char *dest, const char *src, size_t n); // implementation of strncpy
// strdup() from <string.h>:
// Purpose: Creates new dynamically allocated copy of string
// Behaviour:
// 	- Automatically uses malloc to allocate enough space
// 	- Copies the source string
// 	- Returns a point to the new memory
// Return Value:
// 	- A new char * that must be freed by the caller
// 	- NULL on allocation failure
// Important: strdup allocates memory for you
char *string_duplicate(const char *s); // implementation of strdup

// Define HashNode
typedef struct HashNode
{
	char *word;			   // dynamically allocated
	int count;			   // number of occurances
	struct HashNode *next; // next node for chaining
} HashNode;

// Define HashMap
#define TABLE_SIZE 101 // prime number reduces collisions

typedef struct HashMap
{
	HashNode *table[TABLE_SIZE];
} HashMap;

unsigned int hash_function(const char *s);
void hashmap_init(HashMap *map);
void hashmap_insert(HashMap *map, const char *word);
void hashmap_print(HashMap *map);
void hashmap_free(HashMap *map);
#endif // for TEXT_ANALYZER_H
