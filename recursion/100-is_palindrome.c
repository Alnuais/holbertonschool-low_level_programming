#include "main.h"

/**
 * palindrome_length - Calculates the length of a string.
 * @s: String to measure.
 *
 * Return: Length of the string.
 */
static int palindrome_length(char *s)
{
	if (*s == '\0')
		return (0);

	return (1 + palindrome_length(s + 1));
}

/**
 * palindrome_check - Compares characters recursively.
 * @s: String to check.
 * @left: Left character index.
 * @right: Right character index.
 *
 * Return: 1 if palindrome, otherwise 0.
 */
static int palindrome_check(char *s, int left, int right)
{
	if (left >= right)
		return (1);

	if (s[left] != s[right])
		return (0);

	return (palindrome_check(s, left + 1, right - 1));
}

/**
 * is_palindrome - Checks whether a string is a palindrome.
 * @s: String to check.
 *
 * Return: 1 if palindrome, otherwise 0.
 */
int is_palindrome(char *s)
{
	return (palindrome_check(s, 0, palindrome_length(s) - 1));
}
