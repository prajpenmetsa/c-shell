#include "s1.h"
#include "s5.h"

// Global variable to store the initial directory
// char initial_directory[PATH_MAX];
// hello
// Function to initialize the initial directory

void initialize_home_directory() {
    // Allocate memory for initial_directory
    initial_directory = (char *)malloc(PATH_MAX);
    if (initial_directory == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    // Get current working directory
    char path[PATH_MAX];
    if (getcwd(path, sizeof(path)) == NULL) {
        perror("getcwd");
        exit(EXIT_FAILURE);
    }
    strcpy(initial_directory, path);

    // Construct the path for the history file
    char lmao[PATH_MAX];
    snprintf(lmao, sizeof(lmao), "%s%s", initial_directory, HISTORY_FILE);
    // printf("lmao: %s\n", lmao);
    history = lmao;

    // Create the history file
    FILE *file = fopen(lmao, "a");
    if (file == NULL) {
        perror("fopen");
        free(initial_directory);
        exit(EXIT_FAILURE);
    }
    fclose(file);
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