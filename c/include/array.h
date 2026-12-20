#ifndef DS_ARRAY_H
#define DS_ARRAY_H

#include <stdbool.h>

void print_integers(int array[], unsigned int array_length);
void print_characters(char array[], unsigned int array_length,
		      bool without_escape);
/* Returns a new string from calloc(); the caller frees it. */
char *array_to_set(char *list);

#endif
