
#include "main.h"

/**
 * prime_helper - Checks if a number is prime recursively
 * @n: Number to check
 * @i: Divisor to test
 *
 * Return: 1 if prime, 0 otherwise
 */
int prime_helper(int n, int i)
{
	if (i > n / i)
		return (1);

	if (n % i == 0)
		return (0);

	return (prime_helper(n, i + 1));
}

/**
 * is_prime_number - Checks if an integer is a prime number
 * @n: Number to check
 *
 * Return: 1 if prime, 0 otherwise
 */
int is_prime_number(int n)
{
	if (n <= 1)
		return (0);

	return (prime_helper(n, 2));
}

