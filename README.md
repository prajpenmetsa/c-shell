## Overview
This is my submission for the OSN Mini Project 1- Prajna's shell

Hope this README file explains all the specifications, functions, and modules in detail.

## Contents

1. [Specifications](#specifications)
   - [Specification 1: Display Requirement](#specification-1-display-requirement)
   - [Specification 2: Input Requirements](#specification-2-input-requirements)
   - [Specification 3: hop](#specification-3-hop)
   - [Specification 4: reveal](#specification-4-reveal)
   - [Specification 5: log commands](#specification-5-log-commands)
   - [Specification 6: System commands](#specification-6-system-commands)
   - [Specification 7: proclore](#specification-7-proclore)
   - [Specification 8: seek](#specification-8-seek)
2. [Usage Instructions](#usage-instructions)
3. [Project Structure](#project-structure)
4. [Prompts](#prompts)

---

## Specifications

### Specification 1: Display Requirement

The shell must display a prompt in the following format:
`<Username@SystemName:~>`

- **Username**: The current user's username.
- **SystemName**: The name of the system.
- **Directory Path**: The current working directory, with `~` representing the home directory.


### Functions

#### 1. `initialize_home_directory`

**Purpose:**  
This function initializes the shell's home directory and sets up the path for the command history file. It stores the current working directory as the initial directory, which is later used for displaying relative paths.

**Function Signature:**  
```c
void initialize_home_directory();
```

#### 2. `display`

**Purpose:**  
This function displays the shell prompt in the format <Username@SystemName:~>
Retrieves the username using the getpwuid and getuid functions.
Retrieves the system name using the uname function.
Retrieves the current working directory using getcwd.

**Function Signature:**  
```c
void display();
```

### Specification 2: Input Requirements

The shell must support commands separated by `;` or `&`:

- `;` separates commands that should be executed sequentially.
- `&` separates commands that should be executed in the background.

The shell should handle random spaces and tabs in the input. If a command is erroneous, an error message should be printed.

### Functions

#### 1. `display_split`

**Function Signature:**  
```c
void display_split();
```

### Specification 3: hop

The `hop` command changes the current directory of the shell. It supports:

- **Relative and Absolute Paths**: Change to any directory, relative or absolute.
- **Flags**:
  - `.`: Stay in the current directory.
  - `..`: Move to the parent directory.
  - `~`: Move to the home directory.
  - `-`: Move to the previous directory.
  
If multiple arguments are provided, each argument is processed sequentially.

### Functions

#### 1. `hop`

**Purpose:**  
Changing the current working directory based on the path provided by the user. It supports various path arguments, including relative and absolute paths, the home directory (~), the previous directory (-), and the parent directory (..).

**Function Signature:**  
```c
void hop(const char *path);
```

### Specification 4: reveal

The `reveal` command lists files and directories in the specified directory:

- **Flags**:
  - `-l`: Displays extra information (similar to `ls -l`).
  - `-a`: Displays all files, including hidden files.
- The output is color-coded:
  - **Green**: Executable files
  - **White**: Regular files
  - **Blue**: Directories

### Functions

#### 1. `int compare(const void *a, const void *b)`

**Purpose:**  
Sort an array of strings (file or directory names) in lexicographic order.

**Function Signature:**  
```c
int compare(const void *a, const void *b);
```

#### 2. `void display_file_info(const char *path, const char *filename)`

**Purpose:**  
displays detailed information about a file in a long format

**Function Signature:**  
```c
void display_file_info(const char *path, const char *filename)
```

#### 3. `void expand_path(const char *input_path, char *expanded_path, size_t size)`

**Purpose:**  
expands a given path, handling special cases such as the home directory (~) and the previous directory (-).

**Function Signature:**  
```c
void expand_path(const char *input_path, char *expanded_path, size_t size)
```

#### 4. `void reveal(char *flags[], int flag_count, const char *path);`


**Purpose:**  
 lists the files and directories in a specified path, with options to show hidden files and display detailed information.

**Function Signature:**  
```c
void reveal(char *flags[], int flag_count, const char *path);
```

### Specification 5: log commands

The `log` command stores and displays the history of commands executed in the shell:

- **log**: Displays the last 15 commands.
- **log purge**: Clears the log.
- **log execute <index>**: Executes a command from the log by index.
  
Commands containing `;` or `&` are stored as a single line. The `log` command itself is not stored.

### Functions

#### 1. `void add_to_history(const char *command)`

**Purpose:**  
adds a command to the history file, avoiding duplicates and commands containing "log".

**Function Signature:**  
```c
void add_to_history(const char *command);
```


#### 2. `void trim_history()`

**Purpose:**  
trims the history file to ensure it does not exceed a maximum number of lines (MAX_HISTORY).

**Function Signature:**  
```c
void trim_history();
```


#### 3. `void display_history()`

**Purpose:**  
displays the command history with line numbers.

**Function Signature:**  
```c
void display_history();
```

#### 4. `void log_command(const char *command)`

**Purpose:**  
logs a command to history and then trims the history file.

**Function Signature:**  
```c
void log_command(const char *command);
```

#### 5. `void purge_history()`

**Purpose:**  
clears the history file, handling scenarios where the file system is read-only.

**Function Signature:**  
```c
void purge_history();
```

#### 6. `void execute_command_from_log(size_t index)`

**Purpose:**  
executes a command from the history file based on a specified index.

**Function Signature:**  
```c
void execute_command_from_log(size_t index);
```

#### 7. `void handle_log_command(char *subcommand)`

**Purpose:**  
handles subcommands for the log command, such as displaying history, executing a specific command, or purging the history.

**Function Signature:**  
```c
void handle_log_command(char *subcommand);
```


### Specification 6: System commands

The shell supports executing standard system commands in both foreground and background:

- **Foreground**: The shell waits for the process to complete. If the process takes more than 2 seconds, the time is displayed.
- **Background**: The shell does not wait and prints the process ID of the background process. The shell displays a message when the background process completes.

### Functions

#### 1. `void execute_command(char *command, char *args[], int run_in_background)`

**Purpose:**  
handles the execution of a command, either in the foreground or background.

**Function Signature:**  
```c
void execute_command(char *command, char *args[], int run_in_background);
```

#### 2. `void check_background_processes()`

**Purpose:**  
checks the status of background processes and updates the list of background processes accordingly.

**Function Signature:**  
```c
void check_background_processes();
```

#### 3. `void execute_commands()`

**Purpose:**  
manages the main loop for reading and executing user commands.

**Function Signature:**  
```c
void execute_commands;
```

### Specification 7: proclore

The `proclore` command provides information about a process:

- **pid**: Process ID.
- **Process Status**: `R/R+/S/S+/Z`.
- **Process Group**: Group ID.
- **Virtual Memory**: Memory usage.
- **Executable Path**: Path to the executable.

If no argument is provided, `proclore` displays information about the shell itself.


### Functions

#### 1. `void proclore(const char *pid_str)`

**Purpose:**  
Retrieves and prints detailed information about a process specified by its PID (process ID). If no PID is provided, it retrieves information about the current process.

**Function Signature:**  
```c
void proclore(const char *pid_str)
```

### Specification 8: seek

The `seek` command searches for files and directories in a specified directory:

- **Flags**:
  - `-d`: Only search for directories.
  - `-f`: Only search for files.
  - `-e`: If only one match is found, execute or change to that directory.
- The search is color-coded:
  - **Green**: Files
  - **Blue**: Directories
  
The `seek` command supports ignoring file extensions unless the user specifies one.


### Functions

#### 1. `void print_colored(const char *path, int is_dir)`

**Purpose:**  
Prints the file or directory path in a colored format to differentiate between files and directories.

**Function Signature:**  
```c
void print_colored(const char *path, int is_dir);
```

#### 2. `void handle_single_result(const char *result, int is_dir)`

**Purpose:**  
Handles the case where the -e flag is used and only a single result is found.

**Function Signature:**  
```c
void handle_single_result(const char *result, int is_dir)
```

#### 3. `void seek(const char *target_name, const char *target_dir, int only_dirs, int only_files, int use_e_flag, int *count)`

**Purpose:**  
Recursively searches for files and directories that start with the target_name in target_dir. Handles flags to filter results and manages the -e flag if exactly one result is found.

**Function Signature:**  
```c
void seek(const char *target_name, const char *target_dir, int only_dirs, int only_files, int use_e_flag, int *count);
```

---

## Code Modules
- each specification 1-8 has been done in a C file called s<number>.c and corresponding H file.
- eg: specification 5 is done in s5.c, with header file s5.h

### parse.c is a helper file to the main function. 
- It is responsible for interpreting user commands entered into the shell and invoking the appropriate functions to execute those commands. It handles commands such as exit, reveal, log, hop, proclore, and seek, while also providing a default handler for unrecognized commands.

---

## Usage Instructions

1. **Launching the Shell**:
   - Run `gcc *.c` 
   - Run `./a.out`
   
2. **Executing Commands**:
   - Type commands at the prompt. Use `;` to separate multiple commands or `&` to run commands in the background.
   
3. **Using Built-in Commands**:
   - Use `hop`, `reveal`, `log`, `proclore`, and `seek` commands as described in the README.

---

### Project Structure
    - main.c: Entry point of the shell.
    - s1.c - s8.c
    - s1.h - s8.h
    - parse.c: interpreting user commands
    - main.c


## PROMPTS:
- Chat-GPT prompts I used to assist me in this project:
    refer to "ai_documentation.pdf" from the repository



