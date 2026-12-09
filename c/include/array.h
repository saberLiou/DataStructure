#ifndef DS_ARRAY_H
#define DS_ARRAY_H

#include <stdbool.h>

void printIntegers(int array[], unsigned int array_length);
void printCharacters(char array[], unsigned int array_length,
		     bool without_escape);
char *arrayToSet(char *list);

#endif
