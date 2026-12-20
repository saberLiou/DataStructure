#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "array.h"

void print_integers(int array[], unsigned int array_length)
{
	unsigned int i;
	for (i = 0; i < array_length; i++) {
		printf("%d ", array[i]);
	}
	printf("\n");
}

void print_characters(char array[], unsigned int array_length,
		      bool without_escape)
{
	unsigned int i;
	for (i = 0; i < array_length; i++) {
		if (without_escape && array[i] == '\0') {
			break;
		}
		printf("%c ", array[i]);
	}
	printf("\n");
}

char *array_to_set(char *list)
{
	size_t list_length = strlen(list);
	/* Zeroed, with room for the terminator: unused slots read as '\0'. */
	char *set = calloc(list_length + 1, sizeof(char));
	size_t i, j;

	for (i = 0; i < list_length; i++) {
		for (j = 0; set[j] != '\0' && set[j] != list[i]; j++)
			;
		if (set[j] == '\0')
			set[j] = list[i];
	}

	return set;
}
