#include "s3.h"
#include "s1.h"

void hop(const char *path) {
    printf("hop START\n");
    static char previous_dir[PATH_MAX];
    char new_path[PATH_MAX];
    
    // Save the current working directory
    char old_path[PATH_MAX];
    if (getcwd(old_path, sizeof(old_path)) == NULL) {
        perror("getcwd");
        return;
    }

    // If the path is empty, print an error and return
    if (path == NULL || *path == '\0') {
        printf("empty\n");
        fprintf(stderr, "No path provided.\n");
        return;
    }

    // Handle '~' (home directory)
    if (path[0] == '~') {
        const char *home = getenv("HOME");
        if (home == NULL) {
            fprintf(stderr, "HOME environment variable is not set.\n");
            return;
        }
        snprintf(new_path, sizeof(new_path), "%s%s", home, path + 1);
    } else if (strcmp(path, "-") == 0) {
        // Handle '-' (previous directory)
        snprintf(new_path, sizeof(new_path), "%s", previous_dir);
    } else if (strcmp(path, "..") == 0) {
        // Handle '..' (parent directory)
        if (chdir("..") != 0) {
            perror("chdir");
            return;
        }
        // Update the previous directory to the old path
        snprintf(previous_dir, sizeof(previous_dir), "%s", old_path);
        // Print the new current working directory
        char cwd[PATH_MAX];
        if (getcwd(cwd, sizeof(cwd)) == NULL) {
            perror("getcwd");
            return;
        }
        printf("%s\n", cwd);
        return;
    } else {
        // Handle relative and absolute paths
        snprintf(new_path, sizeof(new_path), "%s", path);
    }

    // Change to the new directory
    if (chdir(new_path) != 0) {
        perror("chdir");
        return;
    }

    // Update the previous directory
    snprintf(previous_dir, sizeof(previous_dir), "%s", old_path);

    // Print the new current working directory
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) == NULL) {
        perror("getcwd");
        return;
    }
    printf("%s\n", cwd);
}

int main(){
    char cmd[1024];
    for(int i=0;i<5;i++){
        scanf("%[^\n]",cmd);
        getchar();
    hop(cmd + strlen("hop "));
    }
    
}