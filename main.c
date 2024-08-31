#include "s.h"

void execute_command(char *command);

int main() {
   
    char command[1024];

    while (1) {
        display();
        
        char cwd[PATH_MAX];
        if (getcwd(cwd, sizeof(cwd)) == NULL) {
            perror("getcwd");
            exit(EXIT_FAILURE);
        }

        printf("%s$ ", cwd);

        // Read command line
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("fgets");
            continue;
        }
        printf("%s\n",command);

        // Remove trailing newline character
        command[strcspn(command, "\n")] = '\0';

        // Tokenize the command by ';' and '&'
        char *command = strtok(command, ";");
        while (command != NULL) {
            char *sub_command = strtok(command, "&");
            while (sub_command != NULL) {
                // Trim spaces from the command
                char *trimmed_command = strtok(sub_command, " \t");
                printf("%s",trimmed_command);
                if (trimmed_command != NULL) {
                    // Handle the 'exit' command
                    if (strcmp(trimmed_command, "exit") == 0) {
                        exit(EXIT_SUCCESS);
                    }
                    
                    // Handle the 'hop' command
                    if (strncmp(trimmed_command, "hop ", 4) == 0) {
                        printf("IN hop\n");
                        hop(trimmed_command + 4); // Call hop with the argument after "hop "
                    } else {
                        // Execute other commands
                        execute_command(trimmed_command);
                    }
                }
                
                sub_command = strtok(NULL, "&");
            }
            command = strtok(NULL, ";");
        }
    }

    return 0;
}

void execute_command(char *command) {
    pid_t pid, wpid;
    int status;

    // Create a child process
    if ((pid = fork()) == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // In the child process
        char *args[] = { command, NULL }; // Execute command without arguments for simplicity
        execvp(command, args);
        // If execvp fails
        perror("execvp");
        exit(EXIT_FAILURE);
    } else {
        // In the parent process
        if (strchr(command, '&') != NULL) {
            // Run in background
            printf("Background process ID: %d\n", pid);
        } else {
            // Wait for the child process to complete
            do {
                wpid = waitpid(pid, &status, WUNTRACED);
            } while (!WIFEXITED(status) && !WIFSIGNALED(status));
        }
    }
}
