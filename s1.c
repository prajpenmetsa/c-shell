#include "s1.h"

// Global variable to store the initial directory
static char initial_directory[PATH_MAX];

// Function to initialize the initial directory
void initialize_home_directory() {
    if (getcwd(initial_directory, sizeof(initial_directory)) == NULL) {
        perror("getcwd");
        exit(EXIT_FAILURE);
    }
}

void display() {
    struct passwd *pw = getpwuid(getuid());
    char *username = pw->pw_name;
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

    // Check if the current working directory is within the initial directory
    if (strncmp(cwd, initial_directory, strlen(initial_directory)) == 0 && 
        (cwd[strlen(initial_directory)] == '/' || cwd[strlen(initial_directory)] == '\0')) {
        // Print as relative path
        printf("%s@%s:~%s$ ", username, sys_info.nodename, cwd + strlen(initial_directory));
    } else {
        // Print as absolute path
        printf("%s@%s:%s$ ", username, sys_info.nodename, cwd);
    }
}