#include "main.h"

/**
 * split_line - Extract a single command from a writable line.
 * @line: Input buffer that owns the command text.
 *
 * Return: A newly allocated vector, or NULL on allocation failure.
 */
char **split_line(char *line)
{
	char **args;

	args = malloc(2 * sizeof(*args));
	if (args == NULL)
		return (NULL);
	args[0] = strtok(line, " \t\n");
	args[1] = NULL;
	return (args);
}
