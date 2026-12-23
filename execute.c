#include "main.h"

/**
 * command_error - Report a command failure on standard error.
 * @name: Original shell invocation.
 * @number: Input line number.
 * @command: Command as typed by the user.
 * @error: Error code from a failed operation.
 *
 * Return: 127 for missing commands, otherwise 126.
 */
static int command_error(char *name, size_t number, char *command, int error)
{
	char *message;
	int status = 126;

	if (error == ENOENT || error == ENOTDIR)
	{
		message = "not found";
		status = 127;
	}
	else if (error == EACCES)
		message = "Permission denied";
	else
		message = strerror(error);
	fprintf(stderr, "%s: %lu: %s: %s\n", name,
		(unsigned long)number, command, message);
	return (status);
}

/**
 * wait_for_child - Wait for one child, retrying interrupted waits.
 * @child: Process identifier to collect.
 * @name: Shell invocation used for errors.
 *
 * Return: Child exit status, signal status, or 1 on failure.
 */
static int wait_for_child(pid_t child, char *name)
{
	int status;

	while (waitpid(child, &status, 0) == -1)
	{
		if (errno == EINTR)
			continue;
		perror(name);
		return (1);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}

/**
 * execute_command - Validate and execute a program at a given path.
 * @path: Program path, distinct from the original argument vector.
 * @args: Null-terminated argument vector.
 * @name: Original shell invocation.
 * @number: Input line number.
 *
 * Return: The command status.
 */
int execute_command(char *path, char **args, char *name, size_t number)
{
	struct stat info;
	pid_t child;

	if (stat(path, &info) == -1)
		return (command_error(name, number, args[0], errno));
	if (!S_ISREG(info.st_mode))
		return (command_error(name, number, args[0], EACCES));
	if (access(path, X_OK) == -1)
		return (command_error(name, number, args[0], errno));
	child = fork();
	if (child == -1)
	{
		perror(name);
		return (1);
	}
	if (child == 0)
	{
		execve(path, args, environ);
		_exit(command_error(name, number, args[0], errno));
	}
	return (wait_for_child(child, name));
}
