#include "main.h"

/**
 * get_path - Get PATH from the environment.
 *
 * Return: PATH value, or NULL if not found.
 */
static char *get_path(void)
{
	size_t i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
	}
	return (NULL);
}

/**
 * make_path - Join a PATH directory and a command.
 * @dir: Directory entry.
 * @len: Length of the entry.
 * @cmd: Command name.
 *
 * Return: Allocated pathname or NULL.
 */
static char *make_path(const char *dir, size_t len, char *cmd)
{
	char *path;
	size_t cmd_len = strlen(cmd);

	path = malloc(len + cmd_len + 3);
	if (path == NULL)
		return (NULL);
	if (len == 0)
	{
		path[0] = '.';
		len = 1;
	}
	else
		memcpy(path, dir, len);
	path[len] = '/';
	memcpy(path + len + 1, cmd, cmd_len + 1);
	return (path);
}

/**
 * is_executable - Check whether a file can be executed.
 * @path: Candidate pathname.
 *
 * Return: 1 if executable, 0 otherwise.
 */
static int is_executable(char *path)
{
	struct stat st;

	if (stat(path, &st) == -1)
		return (0);
	if (!S_ISREG(st.st_mode))
		return (0);
	return (access(path, X_OK) == 0);
}

/**
 * search_path - Search PATH directories in their original order.
 * @cmd: Command name.
 * @path_env: Colon-separated PATH directories.
 *
 * Return: Allocated executable pathname or NULL.
 */
static char *search_path(char *cmd, char *path_env)
{
	const char *start = path_env, *end;
	char *candidate;
	int denied = 0;

	while (1)
	{
		end = strchr(start, ':');
		if (end == NULL)
			end = start + strlen(start);
		candidate = make_path(start, (size_t)(end - start), cmd);
		if (candidate == NULL)
			return (NULL);
		if (is_executable(candidate))
			return (candidate);
		if (access(candidate, F_OK) == 0)
			denied = 1;
		free(candidate);
		if (*end == '\0')
			break;
		start = end + 1;
	}
	errno = denied ? EACCES : ENOENT;
	return (NULL);
}

/**
 * resolve_path - Resolve direct paths or search the environment PATH.
 * @command: Command entered by the user.
 *
 * Return: Allocated pathname or NULL.
 */
char *resolve_path(char *command)
{
	char *path_env, *copy;
	size_t len;

	if (strchr(command, '/') != NULL)
	{
		len = strlen(command) + 1;
		copy = malloc(len);
		if (copy != NULL)
			memcpy(copy, command, len);
		return (copy);
	}
	path_env = get_path();
	if (path_env == NULL)
	{
		errno = ENOENT;
		return (NULL);
	}
	return (search_path(command, path_env));
}
