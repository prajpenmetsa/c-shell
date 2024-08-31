#include "s.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>

void proclore(const char *pid_str) {
    FILE *fp;
    char path[PATH_MAX];
    char status[32], exec_path[PATH_MAX];
    int pid, pgrp;
    unsigned long vsize;

    // Use the current process ID if no argument is provided
    if (pid_str == NULL) {
        pid = getpid();
    } else {
        pid = atoi(pid_str);
    }

    // Get the status information
    snprintf(path, sizeof(path), "/proc/%d/status", pid);

    // Debugging: Print the constructed path
    printf("Attempting to open: %s\n", path);

    fp = fopen(path, "r");
    if (fp == NULL) {
        perror("fopen");
        return;
    }

    // Parse the status file to get required information
    while (fgets(path, sizeof(path), fp)) {
        if (sscanf(path, "State:\t%s", status) == 1 ||
            sscanf(path, "Pid:\t%d", &pid) == 1 ||
            sscanf(path, "Tgid:\t%d", &pgrp) == 1 ||
            sscanf(path, "VmSize:\t%lu", &vsize) == 1) {
            // Continue reading other lines
        }
    }
    fclose(fp);

    // Get the executable path
    snprintf(path, sizeof(path), "/proc/%d/exe", pid);
    ssize_t len = readlink(path, exec_path, sizeof(exec_path) - 1);
    if (len != -1) {
        exec_path[len] = '\0';
    } else {
        strcpy(exec_path, "Unknown");
    }

    // Print the gathered information
    printf("pid: %d\n", pid);
    printf("process status: %s\n", status);
    printf("Process Group: %d\n", pgrp);
    printf("Virtual memory: %lu kB\n", vsize);
    printf("executable path: %s\n", exec_path);
}

int main() {
    char input[1024];

    while (1) {
        printf("shell$ ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Failed to read input\n");
            continue;
        }
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        if (strncmp(input, "proclore", 8) == 0) {
            char *pid_str = strtok(input + 9, " ");
            proclore(pid_str);
        } else {
            printf("Unknown command: %s\n", input);
        }
    }

    return 0;
}
