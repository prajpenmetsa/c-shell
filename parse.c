
#include "parse.h"

int parse(char *input) {
    char *command;
        char *original_input = strdup(input);
        command = strtok(input, " ");
        if (command == NULL) {
            free(original_input);
            return 0;
        }
        if (strcmp(command, "exit") == 0) {
            free(original_input);
            return 1;
        } else if (strcmp(command, "reveal") == 0) {
            // Existing reveal command handling
            char *flag_tokens[10];
            int flag_count = 0;
            char *path = NULL;

            char *token = strtok(NULL, " ");
            while (token != NULL && token[0] == '-') {
                if (flag_count < sizeof(flag_tokens) / sizeof(flag_tokens[0])) {
                    flag_tokens[flag_count++] = token;
                }
                token = strtok(NULL, " ");
            }
            path = token ? token : ".";

            reveal(flag_tokens, flag_count, path);
        } else if (strncmp(command, "log", 3) == 0) {
            char *subcommand = strtok(NULL, " ");
            handle_log_command(subcommand);
        } else if (strcmp(command, "hop") == 0) {
            char *hop_path = strtok(NULL, " ");
            hop(hop_path);
        } else if (strcmp(command, "proclore") == 0) {
            char *pid_str = strtok(NULL, " ");
            proclore(pid_str);
        } else if (strcmp(command, "seek") == 0) {
            const char *target_name = NULL;
            const char *target_dir = initial_directory;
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
                int count = 0;
                seek(target_name, target_dir, only_dirs, only_files, use_e_flag, &count);
                if (count == 0) {
                    printf("No match found\n");
                }
            }
        } else {
            // Handling other commands in s2.c
            display_split();
        }
        log_command(original_input); // Log the original input command
        free(original_input);        // Free allocated memory for original input
}