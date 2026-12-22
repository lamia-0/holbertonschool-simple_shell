
#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/stat.h>

extern char **environ;

char *find_command(char *command);
int execute_command(char *path, char **args, char *shell_name);
int handle_line(char *line, char *shell_name, int number, int status);
int is_exit_command(char *line);
int print_environment(void);

#endif /* MAIN_H */

