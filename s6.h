#ifndef S6_H
#define S6_H

#define MAX_ARGS 64
#define MAX_BG_PROCESSES 64

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <limits.h>
#include <sys/utsname.h>
#include <fcntl.h>  // For open(), O_RDWR, etc.

void execute_command(char *command, char *args[], int run_in_background);
void check_background_processes();
void display_prompt();
void execute_commands();

#endif // S6_H
