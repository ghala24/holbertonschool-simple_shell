#include "main.h"

/**
 * write_all - Write every byte of a string.
 * @text: Text to print.
 * @length: Number of bytes.
 *
 * Return: 0 on success, 1 on failure.
 */
static int write_all(const char *text, size_t length)
{
	ssize_t written;

	while (length > 0)
	{
		written = write(STDOUT_FILENO, text, length);
		if (written == -1 && errno == EINTR)
			continue;
		if (written <= 0)
			return (1);
		text += written;
		length -= (size_t)written;
	}
	return (0);
}

/**
 * builtin_env - Print environment variables.
 *
 * Return: 0 on success or 1 on write failure.
 */
int builtin_env(void)
{
	size_t i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (write_all(environ[i], strlen(environ[i])) != 0 ||
		    write_all("\n", 1) != 0)
		{
			perror("env");
			return (1);
		}
	}
	return (0);
}

/**
 * builtin_exit - Free allocated memory and terminate the shell.
 * @args: Allocated argument vector.
 * @line: Allocated input buffer.
 * @status: Last command exit status.
 *
 * Return: Nothing.
 */
void builtin_exit(char **args, char *line, int status)
{
	free(args);
	free(line);
	exit(status);
}
