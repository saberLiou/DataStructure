#include <stdio.h>
#include <stdlib.h>

#include "computing_method_picker.h"
#include "input.h"

unsigned long long sum_recursive(int);
unsigned long long sum_iterative(int);

int main(void)
{
	int method = pick_computing_method(
		"Choose the method to calculate total addition from 1 to a number",
		RECURSIVE_AND_ITERATIVE);
	int number = input_number("Input the number: ", "Wrong number.\n");

	if (number > 0) {
		printf("The total addition from 1 to the number %d is %llu\n",
		       number,
		       (method == RECURSIVE) ? sum_recursive(number)
					     : sum_iterative(number));
	} else {
		printf("The total addition of 0 is 0\n");
	}

	return 0;
}

unsigned long long sum_recursive(int n)
{
	return (n == 0) ? 0 : sum_recursive(n - 1) + n;
}

unsigned long long sum_iterative(int n)
{
	int i;
	unsigned long long result = 0;

	for (i = 0; i <= n; i++) {
		result += i;
	}

	return result;
}