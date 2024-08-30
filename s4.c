#include "s.h"
char prev_directory[PATH_MAX] = "";

int compare(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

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
        printf(" %s %s", pw->pw_name, gr->gr_name);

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
        static char prev_directory[PATH_MAX];
        if (prev_directory[0] == '\0') {
            fprintf(stderr, "Previous directory is not set.\n");
            return;
        }
        snprintf(expanded_path, size, "%s", prev_directory);
    } else {
        snprintf(expanded_path, size, "%s", input_path);
    }

    // Update previous directory to current directory for '-'
    if (strcmp(input_path, "-") == 0) {
        char current_dir[PATH_MAX];
        if (getcwd(current_dir, sizeof(current_dir)) != NULL) {
            strncpy(prev_directory, current_dir, sizeof(prev_directory));
        }
    }
}

void reveal(const char *flags, const char *path) {
    DIR *dir;
    struct dirent *entry;
    char **names = NULL;
    size_t count = 0;
    int show_all = 0;
    int show_long = 0;
    char expanded_path[PATH_MAX];

    // Parse flags
    if (flags != NULL) {
        if (strchr(flags, 'a')) show_all = 1;
        if (strchr(flags, 'l')) show_long = 1;
    }

    // Expand the path to handle symbols like "~", ".", "..", "-"
    expand_path(path, expanded_path, sizeof(expanded_path));

    // Open the directory
    if ((dir = opendir(expanded_path)) == NULL) {
        perror("opendir");
        return;
    }

    // Read all file names
    while ((entry = readdir(dir)) != NULL) {
        if (!show_all && entry->d_name[0] == '.') continue;

        names = realloc(names, sizeof(char *) * (count + 1));
        names[count] = strdup(entry->d_name);
        count++;
    }
    closedir(dir);

    // Sort the file names lexicographically
    qsort(names, count, sizeof(char *), compare);

    // Display the files
    for (size_t i = 0; i < count; i++) {
        printf("%s\n", names[i]);
        free(names[i]);
    }
    free(names);
}

int main() {
    char input[1024];
    char *command;
    char *flags = NULL;
    char *path = NULL;

    while (1) {
        printf("shell$ ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Failed to read input\n");
            continue;
        }
        input[strcspn(input, "\n")] = 0;

        command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "exit") == 0) {
            break;
        }

        if (strcmp(command, "reveal") == 0) {
            flags = strtok(NULL, " ");
            path = strtok(NULL, " ");

            if (path == NULL) {
                path = ".";
            }

            reveal(flags, path);
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}