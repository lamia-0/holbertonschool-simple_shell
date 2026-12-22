
#include "main.h"

/**
 * print_environment - Prints the current environment variables
 *
 * Return: Always 0
 */
int print_environment(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
		printf("%s\n", environ[i]);

	return (0);
}

