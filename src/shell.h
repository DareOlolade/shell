#ifndef _SHELL_H_
#define _SHELL_H_

#define BUFFER_SIZE 1024

//Function prototypes
char *shell_get_input(void);
char **shell_parse_input(char *buffer);
void shell_execute_program(char** args);
void shell_run_loop();

#endif
