#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PATH 1024

// Function to print colored file/directory names
void print_colored(const char *path, int is_dir) {
    if (is_dir) {
        printf("\033[1;34m%s\033[0m\n", path);  // Blue color for directories
    } else {
        printf("\033[1;32m%s\033[0m\n", path);  // Green color for files
    }
}

// Function to handle the -e flag
void handle_single_result(const char *result, int is_dir) {
    if (is_dir) {
        if (chdir(result) == 0) {
            printf("Changed directory to: %s\n", result);
        } else {
            perror("chdir");
        }
    } else {
        print_colored(result, 0);
    }
}

// Recursive function to seek files/directories
void seek(const char *target_name, const char *target_dir, int only_dirs, int only_files, int use_e_flag,int * count) {
    struct dirent *entry;
    DIR *dp;
    char found_path[MAX_PATH];
    int found_count = 0;

    dp = opendir(target_dir);
    if (dp == NULL) {
        perror("opendir");
        return;
    }
    int is_dir;
    // Iterate through the directory entries
    while ((entry = readdir(dp))) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        // Check if the entry starts with the target name
        if (strncmp(entry->d_name, target_name, strlen(target_name)) == 0) {
            snprintf(found_path, sizeof(found_path), "%s/%s", target_dir, entry->d_name);
            struct stat statbuf;
            if (stat(found_path, &statbuf) == 0) {
                is_dir = S_ISDIR(statbuf.st_mode);
                
                if ((only_dirs && !is_dir) || (only_files && is_dir)) {
                    continue;
                }

                // Print the result
                print_colored(found_path, is_dir);
                (*count)++;
            }
        }
    }

    closedir(dp);

    // Recurse into subdirectories if not using -e flag
    // if (!use_e_flag) {
        dp = opendir(target_dir);
        if (dp != NULL) {
            while ((entry = readdir(dp))) {
                if (entry->d_type == DT_DIR && strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
                    snprintf(found_path, sizeof(found_path), "%s/%s", target_dir, entry->d_name);
                    seek(target_name, found_path, only_dirs, only_files, use_e_flag,count);
                }
            }
            closedir(dp);
        }
    // }
    // else {
    if(*count == 1 && use_e_flag) handle_single_result(found_path, is_dir);
    // }
}

// int main() {
//     char input[256];

//     while (1) {
//         // Display the prompt
//         printf("myshell> ");
//         fflush(stdout);

//         // Read the input command
//         if (fgets(input, sizeof(input), stdin) != NULL) {
//             // Remove newline character
//             input[strcspn(input, "\n")] = '\0';

//             // Parse arguments
//             const char *target_name = NULL;
//             const char *target_dir = ".";
//             int only_dirs = 0, only_files = 0, use_e_flag = 0;

//             char *token = strtok(input, " ");
//             if (token == NULL) {
//                 continue;
//             }

//             // Check if the command is "seek"
//             if (strcmp(token, "seek") == 0) {
//                 while ((token = strtok(NULL, " ")) != NULL) {
//                     if (token[0] == '-') {
//                         if (strcmp(token, "-d") == 0) {
//                             only_dirs = 1;
//                         } else if (strcmp(token, "-f") == 0) {
//                             only_files = 1;
//                         } else if (strcmp(token, "-e") == 0) {
//                             use_e_flag = 1;
//                         } else {
//                             break;
//                         }
//                     } else if (target_name == NULL) {
//                         target_name = token;
//                     } else if (target_dir == NULL) {
//                         target_dir = token;
//                     } else {
//                         break;
//                     }
//                 }

//                 if ((only_dirs && only_files) || target_name == NULL) {
//                     printf("Invalid flags!\n");
//                 } else {
//                     int count = 0;
//                     seek(target_name, target_dir, only_dirs, only_files, use_e_flag,&count);
//                     if(count == 0){
//                         printf("No  match found\n");
//                     }
//                 }
//             } else if (strcmp(input, "exit") == 0) {
//                 break;
//             } else {
//                 printf("Command not recognized.\n");
//             }
//         } else {
//             perror("fgets");
//             break;
//         }
//     }

//     return 0;
// }