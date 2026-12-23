#include "main.h"

/**
 * split_line - Split a writable input line into command arguments.
 * @line: Input buffer that owns all token text.
 *
 * Return: An allocated vector of borrowed strings, or NULL on failure.
 */
char **split_line(char *line)
{
	char **args;
	char *token;
	size_t count = 0;

	/* Each pair of adjacent words needs at least one separator. */
	args = malloc((strlen(line) / 2 + 2) * sizeof(*args));
	if (args == NULL)
		return (NULL);
	token = strtok(line, " \t\n");
	while (token != NULL)
	{
		args[count++] = token;
		token = strtok(NULL, " \t\n");
	}
	args[count] = NULL;
	return (args);
}
