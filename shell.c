
#include "main.h"

/**
 * execute_command - Executes a command in a child process
 * @path: Path of the executable
 * @args: Array of command arguments
 * @shell_name: Name of the shell
 *
 * Return: Exit status of the command
 */
int execute_command(char *path, char **args, char *shell_name)
{
	pid_t pid;
	int status;

	pid = fork();
	if (pid == -1)
	{
		perror(shell_name);
		return (1);
	}
	if (pid == 0)
	{
		execve(path, args, environ);
		perror(shell_name);
		_exit(126);
	}
	if (waitpid(pid, &status, 0) == -1)
	{
		perror(shell_name);
		return (1);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}

/**
 * handle_line - Parses and executes a command line
 * @line: Input line
 * @shell_name: Name of the shell
 * @number: Line number
 * @status: Previous exit status
 *
 * Return: Exit status of the command
 */
int handle_line(char *line, char *shell_name, int number, int status)
{
	char *args[256], *token, *path;
	int count = 0;

	token = strtok(line, " \t\r\n");
	while (token != NULL && count < 255)
	{
		args[count++] = token;
		token = strtok(NULL, " \t\r\n");
	}
	if (count == 0)
		return (status);
	args[count] = NULL;
	if (strcmp(args[0], "env") == 0)
		return (print_environment());
	path = find_command(args[0]);
	if (path == NULL)
	{
		fprintf(stderr, "%s: %d: %s: not found\n",
			shell_name, number, args[0]);
		return (127);
	}
	status = execute_command(path, args, shell_name);
	free(path);
	return (status);
}

/**
 * is_exit_command - Checks if a line contains exit
 * @line: Input command line
 *
 * Return: 1 if exit, otherwise 0
 */
int is_exit_command(char *line)
{
	while (*line == ' ' || *line == '\t')
		line++;

	if (strncmp(line, "exit", 4) != 0)
		return (0);

	line += 4;
	while (*line == ' ' || *line == '\t' || *line == '\r')
		line++;

	return (*line == '\n' || *line == '\0');
}

/**
 * main - Runs the simple UNIX shell
 * @argc: Argument count
 * @argv: Argument vector
 *
 * Return: Exit status of the last command
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	size_t length = 0;
	ssize_t nread;
	int status = 0, number = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		nread = getline(&line, &length, stdin);
		if (nread == -1)
			break;

		number++;
		if (is_exit_command(line))
			break;

		status = handle_line(line, argv[0], number, status);
	}
	free(line);
	return (status);
}

