#include "s4.h"

char prev_directory[PATH_MAX] = "";

// Comparison function for qsort
int compare(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

// Function to display file information in long format
void display_file_info(const char *path, const char *filename) {
    struct stat file_stat;
    char full_path[PATH_MAX];
    snprintf(full_path, sizeof(full_path), "%s/%s", path, filename);

    if (stat(full_path, &file_stat) == 0) {
        printf("%c", (S_ISDIR(file_stat.st_mode)) ? 'd' : '-');
        printf("%c", (file_stat.st_mode & S_IRUSR) ? 'r' : '-');
        printf("%c", (file_stat.st_mode & S_IWUSR) ? 'w' : '-');
        printf("%c", (file_stat.st_mode & S_IXUSR) ? 'x' : '-');
        printf("%c", (file_stat.st_mode & S_IRGRP) ? 'r' : '-');
        printf("%c", (file_stat.st_mode & S_IWGRP) ? 'w' : '-');
        printf("%c", (file_stat.st_mode & S_IXGRP) ? 'x' : '-');
        printf("%c", (file_stat.st_mode & S_IROTH) ? 'r' : '-');
        printf("%c", (file_stat.st_mode & S_IWOTH) ? 'w' : '-');
        printf("%c", (file_stat.st_mode & S_IXOTH) ? 'x' : '-');
        printf(" %hu", file_stat.st_nlink);

        struct passwd *pw = getpwuid(file_stat.st_uid);
        struct group *gr = getgrgid(file_stat.st_gid);
        printf(" %s %s", pw ? pw->pw_name : "unknown", gr ? gr->gr_name : "unknown");

        printf(" %ld", (long)file_stat.st_size);

        char timebuf[80];
        struct tm *tm_info;
        tm_info = localtime(&file_stat.st_mtime);
        strftime(timebuf, sizeof(timebuf), "%b %d %H:%M", tm_info);
        printf(" %s", timebuf);

        printf(" %s\n", filename);
    } else {
        perror("stat");
    }
}

// Function to expand path
void expand_path(const char *input_path, char *expanded_path, size_t size) {
    // Handle '~' (home directory)
    if (input_path[0] == '~') {
        const char *home = getenv("HOME");
        if (home == NULL) {
            fprintf(stderr, "HOME environment variable is not set.\n");
            return;
        }
        snprintf(expanded_path, size, "%s%s", home, input_path + 1);
    } else if (strcmp(input_path, "-") == 0) {
        if (prev_directory[0] == '\0') {
            fprintf(stderr, "Previous directory is not set.\n");
            return;
        }
        snprintf(expanded_path, size, "%s", prev_directory);
    } else {
        snprintf(expanded_path, size, "%s", input_path);
    }
}

void reveal(char *flags[], int flag_count, const char *path) {
    DIR *dir;
    struct dirent *entry;
    char **names = NULL;
    size_t count = 0;
    int show_all = 0;
    int show_long = 0;
    char expanded_path[PATH_MAX];
    char current_dir[PATH_MAX];

    // Parse flags
    for (int i = 0; i < flag_count; i++) {
        if (strcmp(flags[i], "-a") == 0) show_all = 1;
        if (strcmp(flags[i], "-l") == 0) show_long = 1;
    }

    // Handle combined flags (e.g., -al, -la)
    char *combined_flags = flags[0];
    if (combined_flags[0] == '-') {
        for (char *flag = combined_flags + 1; *flag != '\0'; ++flag) {
            if (*flag == 'a') show_all = 1;
            if (*flag == 'l') show_long = 1;
        }
    }

    // Handle '..' path
    if (strcmp(path, "..") == 0) {
        if (getcwd(current_dir, sizeof(current_dir)) != NULL) {
            strncpy(prev_directory, current_dir, sizeof(prev_directory) - 1);
            prev_directory[sizeof(prev_directory) - 1] = '\0'; // Ensure null termination
        }
        if (chdir("..") != 0) {
            perror("chdir");
            return;
        }
        expand_path(".", expanded_path, sizeof(expanded_path));
    } 
    else {
        // Expand the path for other cases
        expand_path(path, expanded_path, sizeof(expanded_path));
    }

    // Open the directory
    if ((dir = opendir(expanded_path)) == NULL) {
        perror("opendir");
        return;
    }

    // Read all file names
    while ((entry = readdir(dir)) != NULL) {
        if (!show_all && entry->d_name[0] == '.') continue;

        names = realloc(names, sizeof(char *) * (count + 1));
        if (names == NULL) {
            perror("realloc");
            closedir(dir);
            return;
        }

        names[count] = strdup(entry->d_name);
        count++;
    }
    closedir(dir);

    // Sort the file names lexicographically
    qsort(names, count, sizeof(char *), compare);

    // Display the files
    for (size_t i = 0; i < count; i++) {
        if (show_long) {
            display_file_info(expanded_path, names[i]);
        } else {
            printf("%s\n", names[i]);
        }
        free(names[i]);
    }
    free(names);
}

// int main() {
//     char input[1024];
//     char *command;
//     char *flag_tokens[10]; // Array to hold flag tokens
//     int flag_count = 0;
//     char *path = NULL;

//     while (1) {
//         display();
//         if (fgets(input, sizeof(input), stdin) == NULL) {
//             printf("Failed to read input\n");
//             continue;
//         }
//         input[strcspn(input, "\n")] = 0;

//         command = strtok(input, " ");
//         if (command == NULL) {
//             continue;
//         }

//         if (strcmp(command, "exit") == 0) {
//             break;
//         }

//         if (strcmp(command, "reveal") == 0) {
//             // Reset flag tokens
//             flag_count = 0;
//             char *token = strtok(NULL, " ");
//             while (token != NULL && token[0] == '-') {
//                 if (flag_count < sizeof(flag_tokens)/sizeof(flag_tokens[0])) {
//                     flag_tokens[flag_count++] = token;
//                 }
//                 token = strtok(NULL, " ");
//             }
//             path = token ? token : ".";

//             reveal(flag_tokens, flag_count, path);
//         } else {
//             printf("Unknown command: %s\n", command);
//         }
//     }

//     return 0;
// }
