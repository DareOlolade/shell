#ifndef _BUILTIN_H_
#define _BUILTIN_H_

//struct definitions 
typedef struct{
	char *name;
	int (*func)(char **args);
} Builtin;

// Macros for colors
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define RESET "\033[0m"


// Function prototypes
int builtin_change_directory(char **args);
int builtin_help(char **args);
int builtin_ls(char **args);
int builtin_exit(char **args);
int builtin_pwd(char **args);
int builtin_mkdir(char **args);
int builtin_rm(char **args);
int builtin_touch(char **args);
int builtin_rmdir(char **args);

#endif
