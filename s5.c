#include "s5.h"

void add_to_history(const char *command) {

    static char last_command[MAX_COMMAND_LENGTH] = "";
    
    history = (char *) malloc(sizeof(char)*1023);
    strcpy(history, initial_directory);
    strcpy(history+strlen(history), HISTORY_FILE);
    // printf("History path: %s\n", history);

    // Skip if the command is the same as the previous one
    if (strcmp(command, last_command) == 0) {
        return;
    }

    // Skip storing if command contains "log"
    if (strstr(command, "log") != NULL) {
        return;
    }

    FILE *file = fopen(history, "a");
    if (file == NULL) {
        perror("fopen error");
        return;
    }
    fprintf(file, "%s\n", command);
    fclose(file);

    // Update last_command
    strncpy(last_command, command, sizeof(last_command) - 1);
    last_command[sizeof(last_command) - 1] = '\0';
}

void trim_history() {
    FILE *file = fopen(history, "r+");
    if (file == NULL) {
        perror("fopen");
        return;
    }

    char **lines = NULL;
    size_t count = 0;
    char buffer[MAX_COMMAND_LENGTH];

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
    FILE *file = fopen(history, "r");
    if (file == NULL) {
        perror("fopen");
        return;
    }

    char buffer[MAX_COMMAND_LENGTH];
    int index = 1;
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%d: %s", index++, buffer);
    }

    fclose(file);
}

void log_command(const char *command) {
    add_to_history(command);
    trim_history();
}

// ... (previous code remains the same)

void purge_history() {
    FILE *file = fopen(history, "w");
    // printf("history %s\n", history);
    if (file == NULL) {
        if (errno == EROFS) {
            // Read-only file system, try to recreate the file
            printf("Warning: File system is read-only. Attempting to recreate the history file.\n");
            
            // Remove the existing file
            if (remove(history) != 0) {
                perror("Failed to remove existing history file");
                return;
            }
            
            // Create a new empty file
            file = fopen(history, "w");
            if (file == NULL) {
                perror("Failed to create new history file");
                return;
            }
        } else {
            perror("Failed to open history file");
            return;
        }
    }
    
    // Close the file (whether it's the original or a newly created one)
    fclose(file);
    
    printf("History purged.\n");
}

void execute_command_from_log(size_t index) {
    FILE *file = fopen(history, "r");
    if (file == NULL) {
        perror("fopen");
        return;
    }

    char **lines = NULL;
    size_t count = 0;
    char buffer[MAX_COMMAND_LENGTH];

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        lines = realloc(lines, sizeof(char *) * (count + 1));
        lines[count] = strdup(buffer);
        count++;
    }

    fclose(file);

    if (index == SIZE_MAX) {
        index = count - 1;  // Execute the most recent command
    } else if (index >= count) {
        fprintf(stderr, "Index out of range\n");
        goto cleanup;
    }

    // Remove newline character
    char *command_to_execute = lines[count - index - 1];
    command_to_execute[strcspn(command_to_execute, "\n")] = '\0';

    // Execute the command
    printf("Executing command: %s\n", command_to_execute);
    parse(command_to_execute);

cleanup:
    for (size_t i = 0; i < count; i++) {
        free(lines[i]);
    }
    free(lines);
}

void handle_log_command(char *subcommand) {
    if (subcommand == NULL) {
        display_history();
    } else if (strcmp(subcommand, "execute") == 0) {
        char *index_str = strtok(NULL, " ");
        if (index_str != NULL) {
            size_t index = strtoul(index_str, NULL, 10);
            execute_command_from_log(index);
        } else {
            execute_command_from_log(SIZE_MAX);
        }
    } else if (strcmp(subcommand, "purge") == 0) {
        purge_history();
    } else {
        printf("Unknown log subcommand. Available subcommands: execute, purge\n");
    }
}
