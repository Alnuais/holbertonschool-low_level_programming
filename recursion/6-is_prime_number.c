#include "main.h"

/**
 * prime_helper - Checks for divisors recursively.
 * @n: Input number.
 * @divisor: Current divisor.
 *
 * Return: 1 if prime, otherwise 0.
 */
int prime_helper(int n, int divisor)
{
	if (divisor > n / divisor)
		return (1);

	if (n % divisor == 0)
		return (0);

	return (prime_helper(n, divisor + 1));
}

/**
 * is_prime_number - Checks whether a number is prime.
 * @n: Input number.
 *
 * Return: 1 if prime, otherwise 0.
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);

	return (prime_helper(n, 2));
}
