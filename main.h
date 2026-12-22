
#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

extern char **environ;

int execute_command(char **args, char *shell_name);
int handle_line(char *line, char *shell_name);

#endif /* MAIN_H */

