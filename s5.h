#ifndef S5_H
#define S5_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "s1.h"
#include "s2.h"
#include "s3.h"
#include "s4.h"
#include "s5.h"
#include "s6.h"
#include "s7.h"
#include "s8.h"
#include "parse.h"
#include "globals.h"

#define HISTORY_FILE "/history.log"
#define MAX_HISTORY 15
#define MAX_COMMAND_LENGTH 1024
#define SIZE_MAX 15

void add_to_history(const char *command);
void trim_history();
void display_history();
void log_command(const char *command);
void handle_log_command(char *subcommand);
void purge_history();
void execute_command_from_log(size_t index);

#endif // S5_H
