
#include "main.h"

/**
 * is_executable - Checks whether a path is executable
 * @path: Path to check
 *
 * Return: 1 if executable, otherwise 0
 */
static int is_executable(const char *path)
{
	struct stat st;

	if (stat(path, &st) == -1)
		return (0);
	if (!S_ISREG(st.st_mode))
		return (0);
	return (access(path, X_OK) == 0);
}

/**
 * make_path - Joins a directory and a command
 * @dir: Directory path
 * @len: Length of directory path
 * @command: Command name
 *
 * Return: Allocated path, or NULL on failure
 */
static char *make_path(const char *dir, size_t len, const char *command)
{
	char *path;
	size_t cmd_len;

	cmd_len = strlen(command);
	path = malloc(len + cmd_len + 2);
	if (path == NULL)
		return (NULL);
	if (len > 0)
	{
		memcpy(path, dir, len);
		path[len] = '/';
	}
	memcpy(path + len + (len > 0), command, cmd_len + 1);
	return (path);
}

/**
 * find_command - Finds a command using PATH
 * @command: Command to locate
 *
 * Return: Allocated executable path, or NULL
 */
char *find_command(char *command)
{
	char *path = NULL, *end, *candidate;
	int i;
	size_t len;

	if (strchr(command, '/') != NULL)
		return (is_executable(command) ? strdup(command) : NULL);
	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
		{
			path = environ[i] + 5;
			break;
		}
	}
	if (path == NULL)
		return (NULL);
	while (1)
	{
		end = strchr(path, ':');
		len = end ? (size_t)(end - path) : strlen(path);
		candidate = make_path(path, len, command);
		if (candidate == NULL)
			return (NULL);
		if (is_executable(candidate))
			return (candidate);
		free(candidate);
		if (end == NULL)
			break;
		path = end + 1;
	}
	return (NULL);
}

