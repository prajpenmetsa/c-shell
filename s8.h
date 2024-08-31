#ifndef S8_H
#define S8_H

#define MAX_PATH 1024
void seek(const char *target_name, const char *target_dir, int only_dirs, int only_files, int use_e_flag, int *count);
void print_colored(const char *path, int is_dir);
void handle_single_result(const char *result, int is_dir);
void handle_flags(char *input, int *only_dirs, int *only_files, int *use_e_flag, char **target_name, char **target_dir);

#endif