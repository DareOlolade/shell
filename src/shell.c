#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

/*
** Header file containing function prototypes
*/
#include "shell.h"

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
	
	printf("> ");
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
	//creating child process
	pid_t pid = fork();

	switch(pid){
	case -1:
		perror("Error creating process");
		exit(EXIT_FAILURE);
	case 0:
		//Loading instruction into child process
		if(execve(args[0], args, NULL) == -1){
			perror("Error loading instructions\n");
			return;
		}
		break;
	default:
		//Parent process waiting for child process
		if (wait(NULL) == -1){
			perror("Error waiting for child\n");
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

