#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define BUFFER_SIZE 1024

//Function prototypes
char *get_input(void);
char **parse_input(char *buffer);
void handle_process(char** args);

int main(){

	//Starting REPL
	while(1){

		pid_t pid;
		char *buffer = get_input();
		if (buffer == NULL){
			fprintf(stderr, "Error reading input");
			exit(EXIT_FAILURE);
		}

		char **args = parse_input(buffer);
		if (args == NULL){
			fprintf(stderr, "Error parsing args");
			exit(EXIT_FAILURE);
		}

		//creating child process
		pid = fork();
		switch(pid){
		case -1:
			perror("Error creating process");
			exit(EXIT_FAILURE);
		case 0:
			handle_process(args);
			break;
		default:
			if (wait(NULL) == -1){
				perror("Error waiting for child\n");
			}
			printf("\nPID: %d\n", (int)pid);
		}
	}
	exit(EXIT_SUCCESS);
}

char *get_input(void){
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


char **parse_input(char *buffer){
	int buf_capacity = BUFFER_SIZE;
	int position = 0;
	char *delim = "\t\r\n\a";

	char **tokens = malloc(buf_capacity * sizeof(char *));
	char *token;

	if(tokens == NULL){
		fprintf(stderr, "Error creatings tokens array");
		return NULL;
	}

	token = strtok(buffer, delim);
	while(token != NULL){
		tokens[position] = token;
		position ++;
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

	


void handle_process(char **args){ 
	//loading program instructions into the process
	if(execve(args[0], args, NULL) == -1){
		perror("Error loading instructions\n");
		return;
	}
}
