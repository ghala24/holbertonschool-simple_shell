#ifndef SIMPLE_SHELL_H
#define SIMPLE_SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/wait.h>

extern char **environ;

char **split_line(char *line);
char *resolve_path(char *command);
int builtin_env(void);
void builtin_exit(char **args, char *line, int status);
int command_error(char *name, size_t number, char *command, int error);
int execute_command(char *path, char **args, char *name, size_t number);

#endif
