#include "main.h"

/**
 * sqrt_helper - Searches for a natural square root.
 * @n: Input number.
 * @low: Lower search boundary.
 * @high: Upper search boundary.
 *
 * Return: Natural square root, or -1.
 */
int sqrt_helper(int n, int low, int high)
{
	int mid;
	long square;

	if (low > high)
		return (-1);

	mid = low + (high - low) / 2;
	square = (long)mid * mid;

	if (square == n)
		return (mid);

	if (square > n)
		return (sqrt_helper(n, low, mid - 1));

	return (sqrt_helper(n, mid + 1, high));
}

/**
 * _sqrt_recursion - Returns the natural square root.
 * @n: Input number.
 *
 * Return: Natural square root, or -1.
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);

	return (sqrt_helper(n, 0, n));
}
