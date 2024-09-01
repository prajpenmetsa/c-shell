#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/utsname.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <limits.h>

// Include all necessary header files
#include "s1.h"
#include "s2.h"
#include "s3.h"
#include "s4.h"
#include "s5.h"
#include "s6.h"
#include "s7.h"
#include "s8.h"
#include "parse.h"

// Function declarations
void display();
void display_split();
void hop(const char *path);
void reveal(char *flags[], int flag_count, const char *path);
void log_command(const char *command);
void purge_history();
void execute_command_from_log(size_t index);
void proclore(const char *pid_str);
void seek(const char *target_name, const char *target_dir, int only_dirs, int only_files, int use_e_flag, int *count);

int main() {
    char input[1024];

    initialize_home_directory();

    while (1) {
        display(); // From s1.c

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Failed to read input\n");
            continue;
        }
        input[strcspn(input, "\n")] = 0;

        if (strlen(input) == 0) {
            continue;
        }
        if(parse(input)) continue;
        else break;
        }
}