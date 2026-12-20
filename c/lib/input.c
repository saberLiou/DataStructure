#include <stdio.h>
#include <stdlib.h>

#include "input.h"
#include "validation.h"

/* Discard the rest of the input line, so the next scanf starts on a new one. */
static void discard_line(void)
{
	int c;

	while ((c = getchar()) != '\n' && c != EOF)
		;
}

int input_number(char *description, char error[])
{
	char number_input[MAX_INPUT];

	printf("%s", description);
	scanf("%s", number_input);
	discard_line();

	if (!is_positive_integer_with_zero(number_input)) {
		printf("%s", error);
		exit(1);
	}

	return atoi(number_input);
}

int *input_two_numbers(char *description, char error[])
{
	int *numbers;
	char first_number_input[MAX_INPUT], second_number_input[MAX_INPUT];

	printf("%s", description);
	scanf("%s %s", first_number_input, second_number_input);
	discard_line();

	if (!is_positive_integer_with_zero(first_number_input) ||
	    !is_positive_integer_with_zero(second_number_input)) {
		printf("%s", error);
		exit(1);
	}

	numbers = malloc(2 * sizeof(int));
	numbers[0] = atoi(first_number_input);
	numbers[1] = atoi(second_number_input);
	return numbers;
}

char *input_letters(char *description)
{
	char *list = malloc(MAX_INPUT * sizeof(char));

	printf("%s", description);
	scanf("%s", list);

	return list;
}
