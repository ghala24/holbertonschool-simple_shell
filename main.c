#include "main.h"

/**
 * read_command - Display the interactive prompt and read one line.
 * @line: Address of the reusable input buffer.
 * @capacity: Allocated size of the buffer.
 *
 * Return: Bytes read, or -1 on EOF or error.
 */
static ssize_t read_command(char **line, size_t *capacity)
{
	if (isatty(STDIN_FILENO))
	{
		printf("($) ");
		fflush(stdout);
	}
	return (getline(line, capacity, stdin));
}

/**
 * main - Read and run commands until the input ends.
 * @argc: Number of shell arguments.
 * @argv: Shell invocation, including the original program name.
 *
 * Return: Status of the last command, or 1 on allocation failure.
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	char **args;
	char *path;
	size_t capacity = 0, number = 0;
	int status = 0;

	(void)argc;
	while (read_command(&line, &capacity) != -1)
	{
		number++;
		args = split_line(line);
		if (args == NULL)
		{
			perror(argv[0]);
			status = 1;
			break;
		}
		if (args[0] != NULL)
		{
			if (strcmp(args[0], "exit") == 0)
				builtin_exit(args, line, status);
			else if (strcmp(args[0], "env") == 0)
				status = builtin_env();
			else
			{
				path = resolve_path(args[0]);
				if (path == NULL)
					status = command_error(argv[0], number,
						args[0], errno);
				else
				{
					status = execute_command(path, args,
						argv[0], number);
					free(path);
				}
			}
		}
		free(args);
	}
	free(line);
	return (status);
}
