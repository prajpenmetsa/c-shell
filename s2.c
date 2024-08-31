#include "s2.h"

void display_split() {
    char command[1024];
    struct passwd *pw = getpwuid(getuid());
    char *username = pw->pw_name;

    struct utsname sys_info;
    if (uname(&sys_info) != 0) {
        perror("uname");
        exit(EXIT_FAILURE);
    }

    while (1) {
        char cwd[PATH_MAX];
        if (getcwd(cwd, sizeof(cwd)) == NULL) {
            perror("getcwd");
            exit(EXIT_FAILURE);
        }

        printf("%s@%s:%s$ ", username, sys_info.nodename, cwd);

        if (fgets(command, sizeof(command), stdin) == NULL) {
            printf("fgets failed\n");
            continue;
        }
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "exit") == 0) {
            break;
        }

        char *token = strtok(command, ";&");

        while (token != NULL) {
            // Remove leading spaces
            while (*token == ' ' || *token == '\t') {
                token++;
            }

            char *next_token = strtok(NULL, "");
            int run_in_background = (next_token != NULL && *next_token == '&');

            pid_t pid = fork();
            if (pid < 0) {
                printf("fork failed\n");
                exit(EXIT_FAILURE);
            }

            if (pid == 0) { // Child process
                char *args[100];
                char *arg_token = strtok(token, " \t");
                int i = 0;

                while (arg_token != NULL) {
                    args[i++] = arg_token;
                    arg_token = strtok(NULL, " \t");
                }
                args[i] = NULL;

                if (execvp(args[0], args) == -1) {
                    perror("exec failed");
                    exit(EXIT_FAILURE);
                }
            } else { // Parent process
                if (run_in_background) {
                    printf("PID of background running process: %d\n", pid);
                } else {
                    waitpid(pid, NULL, 0);
                }
            }

            token = strtok(NULL, ";&");
        }
    }
}
