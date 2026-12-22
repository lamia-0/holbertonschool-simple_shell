
#include "main.h"

/**
 * execute_command - Executes a program in a child process
 * @args: NULL-terminated array of command arguments
 * @shell_name: Name of the shell for error messages
 * Return: Exit status of the executed program
 */
int execute_command(char **args, char *shell_name)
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
		execve(args[0], args, environ);
		perror(shell_name);
		_exit(127);
	}
	if (waitpid(pid, &status, 0) == -1)
	{
		perror(shell_name);
		return (1);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (128 + WTERMSIG(status));
}

/**
 * handle_line - Splits a command line and executes it
 * @line: Input line to process
 * @shell_name: Name of the shell for errors
 * Return: Command exit status, or 0 for empty input
 */
int handle_line(char *line, char *shell_name)
{
	char *args[256];
	char *token;
	int count = 0;

	token = strtok(line, " \t\r\n");
	while (token != NULL && count < 255)
	{
		args[count++] = token;
		token = strtok(NULL, " \t\r\n");
	}
	if (count == 0)
		return (0);
	args[count] = NULL;
	return (execute_command(args, shell_name));
}

/**
 * main - Reads and executes commands until end of file
 * @argc: Number of command-line arguments
 * @argv: Command-line argument vector
 * Return: Exit status of the last executed command
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	size_t length = 0;
	ssize_t nread;
	int status = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "#cisfun$ ", 9);
		nread = getline(&line, &length, stdin);
		if (nread == -1)
			break;
		status = handle_line(line, argv[0]);
	}
	free(line);
	return (status);
}

