#include <stdio.h>
#include <stdlib.h>

#include "computing_method_picker.h"
#include "input.h"

#define MAX_NUMBER 20

unsigned long long factorial_recursive(int);
unsigned long long factorial_iterative(int);

int main(void)
{
	int method = pick_computing_method(
		"Choose the method to calculate factorial",
		RECURSIVE_AND_ITERATIVE);
	int number = input_number("Enter a number to get its factorial: ",
				  "Wrong number.\n");

	if (number > MAX_NUMBER) {
		printf("The number %d is too big to calculate its factorial.\n",
		       number);
	} else {
		printf("The factorial of the number %d is: %llu\n", number,
		       (method == RECURSIVE) ? factorial_recursive(number)
					     : factorial_iterative(number));
	}

	return 0;
}

unsigned long long factorial_recursive(int n)
{
	return (n == 0) ? 1 : factorial_recursive(n - 1) * n;
}

unsigned long long factorial_iterative(int n)
{
	unsigned long long result = 1;
	int i;

	for (i = 1; i <= n; i++) {
		result *= i;
	}

	return result;
}