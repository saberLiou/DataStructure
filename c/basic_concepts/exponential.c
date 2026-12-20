#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#include "input.h"

#define USE_LINEAR false

unsigned long long exponential_o_n(int, int);
unsigned long long exponential_o_log_n(long double, int);

int main(void)
{
	int *numbers = input_two_numbers(
		"Enter two numbers (a and b) seperated by a space to calculate a to the power of b: ",
		"Wrong number.\n");
	int a = numbers[0], b = numbers[1];
	free(numbers);
	if (a == 0) {
		printf("Number a must be positive integer.\n");
	} else {
		printf("The %d to the power of %d is: %llu\n", a, b,
		       USE_LINEAR ? exponential_o_n(a, b)
				  : exponential_o_log_n((long double)a, b));
	}

	return 0;
}

unsigned long long exponential_o_n(int a, int b)
{
	return (b == 0) ? 1 : exponential_o_n(a, b - 1) * a;
}

unsigned long long exponential_o_log_n(long double a, int b)
{
	long double ld = (b % 2 == 0) ? 1.0 : a;
	return (b < 2) ? ld : ld * exponential_o_log_n(a * a, b / 2);
}