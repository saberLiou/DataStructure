#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "computing_method_picker.h"
#include "input.h"

int pick_computing_method(char *description, int how_many_methods)
{
	int method = -1;
	char full_description[MAX_INPUT];
	char error[MAX_INPUT] = "Wrong method.\n";

	switch (how_many_methods) {
	case RECURSIVE_AND_ITERATIVE:
		snprintf(full_description, sizeof(full_description), "%s%s",
			 description, "(1. Recursive, 2. Iterative): ");
		method = input_number(full_description, error);
		if (method == RECURSIVE || method == ITERATIVE) {
			return method;
		}
		break;
	case RECURSIVE_AND_ITERATIVE_AND_DYNAMIC_PROGRAMMING:
		snprintf(
			full_description, sizeof(full_description), "%s%s",
			description,
			"(1. Recursive, 2. Iterative, 3. Iterative by Dynamic Programming): ");
		method = input_number(full_description, error);
		if (method == RECURSIVE || method == ITERATIVE ||
		    method == DYNAMIC_PROGRAMMING) {
			return method;
		}
		break;
	}

	printf("%s", error);
	exit(1);
}
