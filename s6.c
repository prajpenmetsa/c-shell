#include "s6.h"
#include "s1.h"
#include <sys/time.h>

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
            perror("exec failed");
            exit(EXIT_FAILURE);
        }
    } else { // Parent process
        if (run_in_background) {
            printf("[%d] %s\n", pid, command);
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
            
            if (time_taken > 2) {
                printf("\nCommand '%s' took %.2ld seconds\n", command, time_taken);
            }
        }
    }
}

void check_background_processes() {
    for (int i = 0; i < bg_process_count; i++) {
        int status;
        pid_t result = waitpid(bg_processes[i], &status, WNOHANG);
        if (result > 0) {
            printf("Background process with PID [%d] has completed.\n", bg_processes[i]);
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

        char *command_str = strtok(input, ";");
        while (command_str != NULL) {
            // Remove leading spaces
            while (*command_str == ' ' || *command_str == '\t') {
                command_str++;
            }

            // Check if the command should be run in the background
            int run_in_background = 0;
            size_t len = strlen(command_str);
            if (len > 0 && command_str[len - 1] == '&') {
                run_in_background = 1;
                command_str[len - 1] = '\0'; // Remove '&' from the command
            }

            // Tokenize the command into arguments
            char *args[MAX_ARGS];
            int arg_count = 0;
            char *token = strtok(command_str, " \t");
            while (token != NULL && arg_count < MAX_ARGS - 1) {
                args[arg_count++] = token;
                token = strtok(NULL, " \t");
            }
            args[arg_count] = NULL;

            // Call the execute_command function with the command string and arguments array
            execute_command(args[0], args, run_in_background);

            command_str = strtok(NULL, ";");
        }
    }
}