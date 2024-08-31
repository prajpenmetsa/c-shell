#include "s6.h"

pid_t bg_processes[MAX_BG_PROCESSES];
int bg_process_count = 0;

void execute_command(char *command, int run_in_background) {
    char *args[MAX_ARGS];
    int arg_count = 0;
    char *token = strtok(command, " \t");

    while (token != NULL && arg_count < MAX_ARGS - 1) {
        args[arg_count++] = token;
        token = strtok(NULL, " \t");
    }
    args[arg_count] = NULL;

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        return;
    }

    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("exec failed");
            exit(EXIT_FAILURE);
        }
    } else { // Parent process
        if (run_in_background) {
            printf("[%d] %s\n", pid, args[0]);
            if (bg_process_count < MAX_BG_PROCESSES) {
                bg_processes[bg_process_count++] = pid;
            }
        } else {
            struct timeval start, end;
            gettimeofday(&start, NULL);

            waitpid(pid, NULL, 0);

            gettimeofday(&end, NULL);
            double time_taken = (end.tv_sec - start.tv_sec) +
                                (end.tv_usec - start.tv_usec) / 1000000.0;

            if (time_taken > 2.0) {
                printf("\nCommand '%s' took %.0f seconds\n", args[0], time_taken);
            }
        }
    }
}

void check_background_processes() {
    for (int i = 0; i < bg_process_count; i++) {
        int status;
        pid_t result = waitpid(bg_processes[i], &status, WNOHANG);
        if (result > 0) {
            printf("[%d] Done\n", bg_processes[i]);
            // Remove the process from the array
            for (int j = i; j < bg_process_count - 1; j++) {
                bg_processes[j] = bg_processes[j + 1];
            }
            bg_process_count--;
            i--; // Recheck this index as we've shifted the array
        }
    }
}

void display_prompt() {
    char *username = getenv("USER");
    struct utsname sys_info;
    if (uname(&sys_info) != 0) {
        perror("uname");
        exit(EXIT_FAILURE);
    }
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) == NULL) {
        perror("getcwd");
        exit(EXIT_FAILURE);
    }
    printf("%s@%s:%s$ ", username, sys_info.nodename, cwd);
}

void execute_commands() {
    char input[1024];

    while (1) {
        display_prompt();
        check_background_processes();

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Failed to read input\n");
            continue;
        }
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        if (strcmp(input, "exit") == 0) {
            break;
        }

        char *command = strtok(input, ";&");
        while (command != NULL) {
            // Remove leading spaces
            while (*command == ' ' || *command == '\t') {
                command++;
            }

            char *next_command = strtok(NULL, ";&");
            int run_in_background = (next_command != NULL && *next_command == '&');

            if (run_in_background) {
                // Remove the '&' from the command
                char *amp = strchr(command, '&');
                if (amp) *amp = '\0';
            }

            execute_command(command, run_in_background);

            // Move to the next command
            command = strtok(next_command, ";&");
        }
    }
}