#include "s5.h"

#define HISTORY_FILE "history.log"
#define MAX_HISTORY 15

void add_to_history(const char *command) {
    static char last_command[1024] = "";
    
    // Skip if the command is the same as the previous one
    if (strcmp(command, last_command) == 0) {
        return;
    }

    // Skip storing if command contains "log"
    if (strstr(command, "log") != NULL) {
        return;
    }

    FILE *file = fopen(HISTORY_FILE, "a");
    if (file == NULL) {
        printf("fopen error");
        return;
    }
    fprintf(file, "%s\n", command);
    fclose(file);

    // Update last_command
    strncpy(last_command, command, sizeof(last_command) - 1);
    last_command[sizeof(last_command) - 1] = '\0';
}

void trim_history() {
    FILE *file = fopen(HISTORY_FILE, "r+");
    if (file == NULL) {
        perror("fopen");
        return;
    }

    char **lines = NULL;
    size_t count = 0;
    char buffer[1024];

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        lines = realloc(lines, sizeof(char *) * (count + 1));
        lines[count] = strdup(buffer);
        count++;
    }

    // If more than MAX_HISTORY lines, remove the oldest
    if (count > MAX_HISTORY) {
        // Move the file pointer to the beginning
        fseek(file, 0, SEEK_SET);

        // Write the latest MAX_HISTORY lines back to the file
        for (size_t i = count - MAX_HISTORY; i < count; i++) {
            fprintf(file, "%s", lines[i]);
        }

        // Truncate the file to remove the old lines
        ftruncate(fileno(file), ftell(file));
    }

    for (size_t i = 0; i < count; i++) {
        free(lines[i]);
    }
    free(lines);
    fclose(file);
}

void display_history() {
    FILE *file = fopen(HISTORY_FILE, "r");
    if (file == NULL) {
        perror("fopen");
        return;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }

    fclose(file);
}

void log_command(const char *command) {
    add_to_history(command);
    trim_history();
}

void purge_history() {
    FILE *file = fopen(HISTORY_FILE, "w");
    if (file == NULL) {
        perror("fopen");
        return;
    }
    // Truncate the file
    fclose(file);
}

void execute_command_from_log(size_t index) {
    FILE *file = fopen(HISTORY_FILE, "r");
    if (file == NULL) {
        perror("fopen");
        return;
    }

    char **lines = NULL;
    size_t count = 0;
    char buffer[1024];

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        lines = realloc(lines, sizeof(char *) * (count + 1));
        lines[count] = strdup(buffer);
        count++;
    }

    fclose(file);

    if (index >= count) {
        fprintf(stderr, "Index out of range\n");
        for (size_t i = 0; i < count; i++) {
            free(lines[i]);
        }
        free(lines);
        return;
    }

    // Command is selected from the end (most recent) to the start (oldest)
    char *command_to_execute = lines[count - index - 1];

    // Remove newline character
    command_to_execute[strcspn(command_to_execute, "\n")] = '\0';

    // Execute the command
    printf("Executing command: %s\n", command_to_execute);
    system(command_to_execute);

    for (size_t i = 0; i < count; i++) {
        free(lines[i]);
    }
    free(lines);
}

// int main() {
//     char input[1024];
//     while (1) {
//         printf("shell$ ");
//         if (fgets(input, sizeof(input), stdin) == NULL) {
//             printf("Failed to read input\n");
//             continue;
//         }
//         input[strcspn(input, "\n")] = 0;

//         // Handle commands separated by ';' or '&'
//         char *command = strtok(input, ";&");
//         while (command != NULL) {
//             // Skip leading whitespace
//             while (*command == ' ') command++;

//             // Skip empty commands
//             if (*command != '\0') {
//                 if (strcmp(command, "exit") == 0) {
//                     return 0;
//                 }

//                 if (strcmp(command, "log") == 0) {
//                     display_history();
//                 } else if (strcmp(command, "purge") == 0) {
//                     purge_history();
//                 } else if (strncmp(command, "log execute ", 12) == 0) {
//                     size_t index = strtoul(command + 12, NULL, 10);
//                     execute_command_from_log(index);
//                 } else {
//                     log_command(command);
//                     // Execute the command or handle it here
//                     system(command);
//                 }
//             }

//             command = strtok(NULL, ";&");
//         }
//     }

//     return 0;
// }
