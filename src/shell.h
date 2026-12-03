#ifndef _SHELL_H_
#define _SHELL_H_

#define BUFFER_SIZE 1024
#define SYSTEM_EXECUTABLES_PATH "/usr/bin"

// Macros for colors
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define RESET "\033[0m"

//Function prototypes
char *shell_get_input(void);
char **shell_parse_input(char *buffer);
void shell_execute_program(char** args);
void shell_run_loop();

#endif
