#include "s2.h"

void display_split() {
    char command[1024];
    char *username = getenv("USER");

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
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "exit") == 0) {
            break;
        }
        
        char *token = strtok(command, ";&");

        while (token != NULL) {
            char *next_char = token + strlen(token) + 1;
            int run_in_background = (*next_char == '&');

            pid_t pid = fork();
            if (pid < 0) {
                printf("fork failed\n");
                exit(EXIT_FAILURE);
            }

            if (pid == 0) {
                char *args[100];
                char *arg_token = strtok(token, " ");
                int i = 0;

                while (arg_token != NULL) {
                    args[i++] = arg_token;
                    arg_token = strtok(NULL, " ");
                }
                args[i] = NULL;

                execvp(args[0], args);
                printf("exec failed\n");
                exit(EXIT_FAILURE);
            }

            if (run_in_background) {
                printf("PID of background running process: %d\n", pid);
            } else {
                waitpid(pid, NULL, 0);
            }

            token = strtok(NULL, ";&");
        }
    }
}