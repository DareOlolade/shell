#ifndef _BUILTIN_H_
#define _BUILTIN_H_

//struct definitions 
typedef struct{
	char *name;
	int (*func)(char **args);
} Builtin;

// Function prototypes
int builtin_change_directory(char **args);
int builtin_help(char **args);
int builtin_ls(char **args);
int builtin_exit(char **args);

#endif
