
#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

int execute_command(char *command, char *shell_name);
extern char **environ;
#endif /* MAIN_H */

