#include <ctype.h>
#include <stdbool.h>
#include <string.h>

#include "validation.h"

bool is_positive_integer_with_zero(char input[])
{
	size_t i;

	for (i = 0; i < strlen(input); i++) {
		if (!isdigit(input[i])) {
			return false;
		}
	}

	return true;
}
