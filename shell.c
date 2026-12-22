
#include "main.h"


/**
 * execute_command - Executes a command in a child process
 * @command: Command to execute
 * @shell_name: Name of the shell program
 *
 * Return: Exit status of the child process
 */
int execute_command(char *command, char *shell_name)
{
	pid_t pid;
	int status;
	char *args[2];

	args[0] = command;
	args[1] = NULL;

	pid = fork();
	if (pid == -1)
	{
		perror(shell_name);
		return (1);
	}

	if (pid == 0)
	{
		execve(command, args, environ);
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

	return (1);
}

/**
 * main - Entry point of the simple shell
 * @argc: Number of arguments
 * @argv: Array of arguments
 *
 * Return: Last command exit status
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

		if (nread > 0 && line[nread - 1] == '\n')
			line[nread - 1] = '\0';

		if (line[0] == '\0')
			continue;

		status = execute_command(line, argv[0]);
	}

	free(line);
	return (status);
}

