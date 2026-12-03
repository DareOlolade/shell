#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/stat.h>

/*
** Header file containing function prototypes
*/
#include "shell.h"
#include "builtin.h"


/*
** Gets input by reading the characters one after the other with the
** getchar() function that comes with c standard library untill 
** end of fill is reached. Returns the buffer containing all the
** characters read.
*/
char *shell_get_input(void){
	int ch;
	int position = 0;
	int capacity = BUFFER_SIZE;

	char *buffer = malloc(sizeof(char) * capacity);
	if (buffer == NULL){
		fprintf(stderr, "Error allocating buffer");
		return NULL;
	}

	size_t dirbuf_size = 64;
	char dirbuf[dirbuf_size];
	char *dirname;

	if ((dirname = getcwd(dirbuf, dirbuf_size)) == NULL){
		perror("getcwd");
		return NULL;
	}

	printf(GREEN "\n%s\n> " RESET, dirname);
	while(1){
		ch = getchar(); 
		if(ch == EOF || ch == '\n'){
			buffer[position] = '\0';
			return buffer;
		}

		buffer[position] = ch;
		position++;

		if (position == capacity){
			capacity += BUFFER_SIZE;
			buffer = realloc(buffer, capacity * sizeof(char));
			if (buffer == NULL){
				fprintf(stderr, "Error reallocating buffer");
				return NULL;
			}
		}
	}
	return buffer;
	
}


/*
** Take in a buffer of characters and parses it by using the strtok function 
** breaking the string of characters into tokens 
*/
char **shell_parse_input(char *buffer){
	int buf_capacity = BUFFER_SIZE;
	int position = 0;
	char *delim = " \t\r\n\a";

	char **tokens = malloc(buf_capacity * sizeof(char *));
	char *token;
	if(tokens == NULL){
		fprintf(stderr, "Error creatings tokens array");
		return NULL;
	}

	//Breaking char buffer into tokens by using specified delimiters
	token = strtok(buffer, delim);
	while(token != NULL){
		tokens[position] = token;
		position ++;

		//Reallocating buffer when input suppases buffer
		if (position == buf_capacity){
			buf_capacity += BUFFER_SIZE;
			tokens = realloc(tokens, buf_capacity * sizeof(char));
			if (tokens == NULL){
				fprintf(stderr, "Error reallocating tokens array");
				return NULL;
			}
		}


		token = strtok(NULL, delim);
	}
	tokens[position] = NULL;
	return tokens;
}

	

/*
** Takes in a pointer to an array of pointers which contain args needed to
** start the process, creates a child process and load the 
** program instrutions into the process by using  the execve system call.
*/
void shell_execute_program(char **args){ 
	//checking for builtin instruction
	Builtin builtin[] = {
		{"cd", &builtin_change_directory},
		{"exit", &builtin_exit},
		{"help", &builtin_help},
		{"ls", &builtin_ls},
		{"pwd", &builtin_pwd},
		{"mkdir", &builtin_mkdir},
		{"rm", &builtin_rm},
		{"rmdir", &builtin_rmdir},
		{"touch", &builtin_touch}
	};
	int builtin_length = (int)(sizeof(builtin) / sizeof(Builtin));

	//check if the instruction is a builtin instruction else 
	for (int i = 0; i < builtin_length; i++){
		if (strcmp(args[0], builtin[i].name) == 0){
				builtin[i].func(args);
				return;
		}
	}
		
	//creating child process since program is not builtin
	pid_t pid = fork();
	switch(pid){
	case -1:
		perror("fork");
		exit(EXIT_FAILURE);
	case 0:
		// Constructing path for system executables
		char *path = malloc(sizeof(char) * BUFFER_SIZE);
		snprintf(path, BUFFER_SIZE, "%s/%s", SYSTEM_EXECUTABLES_PATH,args[0]); 

		// Checking if program can be found in system executables
		struct stat filestats;
		if (stat(path, &filestats) == 0 ){
			args[0] = path;
		}

		//Loading instruction into child process
		if(execve(args[0], args, NULL) == -1){
			perror("execve");
			exit(EXIT_FAILURE);
		}
		break;

	default:
		//Parent process waiting for child process
		if (wait(NULL) == -1){
			perror("child\n");
		}
	}

}

/*
** start the shell in an infinite loop untill the shell is exited
*/
void shell_run_loop(void){
	while(1){
		//Reading the user input
		char *buffer = shell_get_input();
		if (buffer == NULL){
			fprintf(stderr, "Error reading input");
			exit(EXIT_FAILURE);
		}
		
		//Parsing the user input into args
		char **args = shell_parse_input(buffer);
		if (args == NULL){
			fprintf(stderr, "Error parsing args");
			exit(EXIT_FAILURE);
		}

		//Executing program based on user input
		shell_execute_program(args);

	}
}

