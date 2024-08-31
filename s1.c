#include "s1.h"

void display() {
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

    // Display the prompt with username, host, and current directory
    printf("%s@%s:%s$ ", username, sys_info.nodename, cwd);
}
