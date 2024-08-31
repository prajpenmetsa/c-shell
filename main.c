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

#define HISTORY_FILE "history.log"
#define MAX_HISTORY 15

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
    char *command;
    char *flag_tokens[10];
    int flag_count = 0;
    char *path = NULL;
    initialize_home_directory();
    while (1) {
        display(); // From s1.c
        printf("check 1\n");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Failed to read input\n");
            continue;
        }
        input[strcspn(input, "\n")] = 0;

        command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }
        printf("check 2\n");
        if (strcmp(command, "exit") == 0) {
            break;
        }
        
        if (strcmp(command, "reveal") == 0) {
    printf("check reveal\n");

    // Initialize flag tokens and path
    char *flag_tokens[MAX_ARGS];
    int flag_count = 0;
    char *path = NULL;

    // Tokenize the rest of the input
    char *token = strtok(NULL, " ");

    // Collect flags
    while (token != NULL && token[0] == '-') {
        if (flag_count < sizeof(flag_tokens)/sizeof(flag_tokens[0])) {
            flag_tokens[flag_count++] = token;
        }
        token = strtok(NULL, " ");
    }

    // Determine path
    path = token ? token : ".";

    printf("check reveal 2\n");

    // Call the reveal function with flags and path
    reveal(flag_tokens, flag_count, path);

        } else if (strcmp(command, "log") == 0) {
            printf("check log\n");
            // Handle log command (s5.c)
            char *subcommand = strtok(NULL, " ");
            if (subcommand == NULL) {
                display_history();
            } else if (strcmp(subcommand, "execute") == 0) {
                char *index_str = strtok(NULL, " ");
                if (index_str != NULL) {
                    size_t index = strtoul(index_str, NULL, 10);
                    execute_command_from_log(index);
                }
            }
        } else if (strcmp(command, "purge") == 0) {
            printf("check purge\n");
            // Handle purge command (s5.c)
            purge_history();
        } else if (strcmp(command, "hop") == 0) {
            printf("check hop\n");
            // Handle hop command (s3.c)
            char *hop_path = strtok(NULL, "");
            hop(hop_path);
        } else if (strcmp(command, "proclore") == 0) {
            printf("check proclore\n");
            // Handle proclore command (s7.c)
            char *pid_str = strtok(NULL, " ");
            proclore(pid_str);
        } else if (strcmp(command, "seek") == 0) {
            printf("check seek\n");
            // Handle seek command (s6.c)
            const char *target_name = NULL;
            const char *target_dir = ".";
            int only_dirs = 0, only_files = 0, use_e_flag = 0;
            char *token;
            while ((token = strtok(NULL, " ")) != NULL) {
                if (token[0] == '-') {
                    if (strcmp(token, "-d") == 0) only_dirs = 1;
                    else if (strcmp(token, "-f") == 0) only_files = 1;
                    else if (strcmp(token, "-e") == 0) use_e_flag = 1;
                } else if (target_name == NULL) {
                    target_name = token;
                } else if (target_dir == NULL) {
                    target_dir = token;
                }
            }
            if (target_name != NULL) {
                printf("check seek\n");
                int count = 0;
                seek(target_name, target_dir, only_dirs, only_files, use_e_flag, &count);
                if (count == 0) {
                    printf("No match found\n");
                }
            }
        } else {
            printf("check split\n");
            // Handle other commands (s2.c)
            display_split();
        }

        // Log the command (s5.c)
        log_command(input);
    }

    return 0;
}