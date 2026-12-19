
#include "main.h"
#include <stdio.h>

/**
 * close_files - Closes two file descriptors
 * @fd_from: Source file descriptor
 * @fd_to: Destination file descriptor
 */
void close_files(int fd_from, int fd_to)
{
	if (close(fd_from) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd_from);
		exit(100);
	}
	if (close(fd_to) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd_to);
		exit(100);
	}
}

/**
 * copy_content - Copies data from source to destination
 * @fd_from: Source file descriptor
 * @fd_to: Destination file descriptor
 * @from: Source filename
 * @to: Destination filename
 */
void copy_content(int fd_from, int fd_to, char *from, char *to)
{
	char buffer[1024];
	ssize_t bytes_read, bytes_written, total;

	while ((bytes_read = read(fd_from, buffer, 1024)) > 0)
	{
		total = 0;
		while (total < bytes_read)
		{
			bytes_written = write(fd_to, buffer + total,
					      bytes_read - total);
			if (bytes_written <= 0)
			{
				dprintf(STDERR_FILENO,
					"Error: Can't write to %s\n", to);
				exit(99);
			}
			total += bytes_written;
		}
	}
	if (bytes_read == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't read from file %s\n", from);
		exit(98);
	}
}

/**
 * main - Copies the content of one file to another
 * @argc: Number of arguments
 * @argv: Array of arguments
 *
 * Return: 0 on success
 */
int main(int argc, char *argv[])
{
	int fd_from, fd_to;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}

	fd_from = open(argv[1], O_RDONLY);
	if (fd_from == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't read from file %s\n", argv[1]);
		exit(98);
	}

	fd_to = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (fd_to == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't write to %s\n", argv[2]);
		exit(99);
	}

	copy_content(fd_from, fd_to, argv[1], argv[2]);
	close_files(fd_from, fd_to);

	return (0);
}

