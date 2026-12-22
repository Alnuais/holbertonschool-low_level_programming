#include "main.h"
#include <stdio.h>

/**
 * close_file - Closes a file descriptor.
 * @fd: File descriptor to close.
 */
void close_file(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * read_error - Reports a file reading error.
 * @filename: Name of the source file.
 */
void read_error(char *filename)
{
	dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", filename);
	exit(98);
}

/**
 * write_error - Reports a file writing error.
 * @filename: Name of the destination file.
 */
void write_error(char *filename)
{
	dprintf(STDERR_FILENO, "Error: Can't write to %s\n", filename);
	exit(99);
}

/**
 * main - Copies the contents of one file to another.
 * @argc: Number of arguments.
 * @argv: Array of arguments.
 *
 * Return: 0 on success.
 */
int main(int argc, char **argv)
{
	int from, to;
	ssize_t bytes_read, bytes_written;
	char buffer[1024];

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}

	from = open(argv[1], O_RDONLY);
	if (from == -1)
		read_error(argv[1]);

	to = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (to == -1)
		write_error(argv[2]);

	while ((bytes_read = read(from, buffer, 1024)) > 0)
	{
		bytes_written = write(to, buffer, bytes_read);
		if (bytes_written != bytes_read)
			write_error(argv[2]);
	}

	if (bytes_read == -1)
		read_error(argv[1]);

	close_file(from);
	close_file(to);

	return (0);
}
