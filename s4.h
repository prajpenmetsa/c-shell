#ifndef S4_H
#define S4_H

#define MAX_PATH 1024

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <sys/stat.h>
#include <time.h>
#include <sys/types.h>
#include <dirent.h>
#include <pwd.h>
#include <grp.h>
#include <errno.h>
#include "s1.h"

// External variable to store the previous directory
extern char prev_directory[PATH_MAX];

// Function declarations
int compare(const void *a, const void *b);
void display_file_info(const char *path, const char *filename);
void expand_path(const char *input_path, char *expanded_path, size_t size);
void reveal(char *flags[], int flag_count, const char *path);

#endif // REVEAL_H
