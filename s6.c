#include "s6.h"
#include "s1.h"
#include <sys/time.h>

#define MAX_ARGS 64
#define MAX_COMMANDS 10
#define MAX_BG_PROCESSES 128

pid_t bg_processes[MAX_BG_PROCESSES];
int bg_process_count = 0;

void execute_command(char *command, char *args[], int run_in_background) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        return;
    }

    if (pid == 0) { // Child process
        if (execvp(command, args) == -1) {
            printf("failed");
            exit(EXIT_FAILURE);
        }
    } else { // Parent process
        if (run_in_background) {
            if (bg_process_count < MAX_BG_PROCESSES) {
                bg_processes[bg_process_count++] = pid;
                printf("[%d] %s\n", pid, command); // Print the PID of the background process
            } else {
                printf("Maximum number of background processes reached\n");
            }
        } else {
            struct timeval start, end;
            gettimeofday(&start, NULL);

            waitpid(pid, NULL, 0);

            gettimeofday(&end, NULL);
            long time_taken = (end.tv_sec - start.tv_sec); // Rounded down to seconds
            
            if (time_taken > 2) {
                printf("\nCommand '%s' took %ld seconds\n", command, time_taken);
            }
        }
    }
}

void check_background_processes() {
    for (int i = 0; i < bg_process_count; i++) {
        int status;
        pid_t result = waitpid(bg_processes[i], &status, WNOHANG);
        if (result > 0) {
            if (WIFEXITED(status)) {
                printf("[%d] exited normally with status %d\n", bg_processes[i], WEXITSTATUS(status));
            } else if (WIFSIGNALED(status)) {
                printf("[%d] terminated by signal %d\n", bg_processes[i], WTERMSIG(status));
            }
            
            // Remove the process from the array
            for (int j = i; j < bg_process_count - 1; j++) {
                bg_processes[j] = bg_processes[j + 1];
            }
            bg_process_count--;
            i--; // Recheck this index as we've shifted the array
        }
    }
}

void execute_commands() {
    char input[1024];

    while (1) {
        display();
        check_background_processes();

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Failed to read input\n");
            continue;
        }
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        if (strcmp(input, "exit") == 0) {
            break;
        }

        char *commands[MAX_COMMANDS];
        int command_count = 0;

        // Split input into separate commands
        char *command_str = strtok(input, ";");
        while (command_str != NULL && command_count < MAX_COMMANDS) {
            commands[command_count++] = strdup(command_str);
            command_str = strtok(NULL, ";");
        }

        // Process each command
        for (int i = 0; i < command_count; i++) {
            char *current_command = commands[i];

            // Remove leading and trailing spaces
            while (*current_command == ' ' || *current_command == '\t') {
                current_command++;
            }
            int len = strlen(current_command);
            while (len > 0 && (current_command[len-1] == ' ' || current_command[len-1] == '\t')) {
                current_command[--len] = '\0';
            }

            // Check if the command should run in the background
            int run_in_background = 0;
            if (len > 0 && current_command[len - 1] == '&') {
                run_in_background = 1;
                current_command[len - 1] = '\0'; // Remove '&' from the command
            }

            // Tokenize the command into arguments
            char *args[MAX_ARGS];
            int arg_count = 0;
            char *token = strtok(current_command, " \t");
            while (token != NULL && arg_count < MAX_ARGS - 1) {
                args[arg_count++] = token;
                token = strtok(NULL, " \t");
            }
            args[arg_count] = NULL;

            if (arg_count > 0) {
                // Execute the command
                execute_command(args[0], args, run_in_background);
            }
        }

        // Free allocated memory for commands
        for (int i = 0; i < command_count; i++) {
            free(commands[i]);
        }
    }
}
