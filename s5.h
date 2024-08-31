#ifndef S5_H
#define S5_H

#define HISTORY_FILE "history.log"
#define MAX_HISTORY 15

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void add_to_history(const char *command);
void trim_history();
void display_history();
void log_command(const char *command);
void purge_history();
void execute_command_from_log(size_t index);

#endif // S5_H
