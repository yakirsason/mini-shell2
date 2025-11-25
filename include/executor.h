#ifndef EXECUTOR_H
#define EXECUTOR_H

void execute_command(char **args);

int is_builtin(char **args);
void run_builtin(char **args);

#endif
