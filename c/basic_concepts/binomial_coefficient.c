#include <stdio.h>
#include <stdlib.h>

#include "input.h"

int binomial_coefficient(int, int);

int main(void)
{
	int *numbers = input_two_numbers(
		"Enter two numbers seperated by a space to get their combinations amount: ",
		"Wrong number.\n");
	int n = numbers[0], m = numbers[1];
	free(numbers);

	printf("The combinations amount of (%d, %d) is: %d\n", n, m,
	       (n < m) ? 0 : binomial_coefficient(n, m));

	return 0;
}

int binomial_coefficient(int n, int m)
{
	return (m == 0 || n == m) ? 1
				  : binomial_coefficient(n - 1, m) +
					    binomial_coefficient(n - 1, m - 1);
}