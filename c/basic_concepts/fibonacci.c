#include <stdio.h>
#include <stdlib.h>

#include "computing_method_picker.h"
#include "input.h"

unsigned long long fibonacci_recursive(int);
unsigned long long fibonacci_iterative(int);
unsigned long long fibonacci_iterative_by_dynamic_programming(int);

int main(void)
{
	int method = pick_computing_method(
		"Choose the method to get Fibonacci number",
		RECURSIVE_AND_ITERATIVE_AND_DYNAMIC_PROGRAMMING);
	int number = input_number("Input the number: ", "Wrong number.\n");

	unsigned long long result;
	if (method == RECURSIVE) {
		result = fibonacci_recursive(number);
	} else if (method == ITERATIVE) {
		result = fibonacci_iterative(number);
	} else {
		result = fibonacci_iterative_by_dynamic_programming(number);
	}
	printf("The Fibonacci number: %llu\n", result);

	return 0;
}

unsigned long long fibonacci_recursive(int n)
{
	return (n == 0 || n == 1) ? (unsigned long long)n
				  : fibonacci_recursive(n - 1) +
					    fibonacci_recursive(n - 2);
}

unsigned long long fibonacci_iterative(int n)
{
	if (n == 0 || n == 1)
		return n;

	unsigned long long first = 0, second = 1, result = 1;
	int i;
	for (i = 2; i <= n; i++) {
		result = first + second;
		first = second;
		second = result;
	}

	return result;
}

unsigned long long fibonacci_iterative_by_dynamic_programming(int n)
{
	if (n == 0 || n == 1)
		return n;

	int i;
	unsigned long long f[n + 1];
	f[0] = 0;
	f[1] = 1;

	for (i = 2; i <= n; i++) {
		f[i] = f[i - 1] + f[i - 2];
	}

	return f[n];
}