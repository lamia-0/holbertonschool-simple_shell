
#include "main.h"

/**
 * execute_command - Executes a program in a child process
 * @path: Full path of the executable
 * @args: NULL-terminated array of arguments
 * @shell_name: Name of the shell
 *
 * Return: Exit status of the executed command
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
 * @number: Input line number
 * @status: Previous command status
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
 * main - Runs the simple UNIX shell
 * @argc: Argument count
 * @argv: Argument vector
 *
 * Return: Exit status of the last command
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	char *command;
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
		command = strtok(line, " \t\r\n");
		if (command == NULL)
			continue;
		if (strcmp(command, "exit") == 0)
			break;
		status = handle_line(command, argv[0], number, status);
	}
	free(line);
	return (status);
}

