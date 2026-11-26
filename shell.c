#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

void handle_process(const char *path);

int main(){

	//initializing buffer
	char *buf = malloc(BUFFER_SIZE * sizeof(char));
	if(buf == NULL){
		fprintf(stderr, "Error getting buffer");
	}

	while(1){
		pid_t pid;

		printf("> ");
		scanf("%s", buf);

		//creating child process
		pid = fork();
		switch(pid){
		case -1:
			perror("Error creating process");
			exit(EXIT_FAILURE);
		case 0:
			handle_process(&buf[0]);

		default:
			if (wait(NULL) == -1){
				perror("Error waiting for child\n");
			}
			printf("PID: %d\n", (int)pid);
		}
	}

	free(buf);
	exit(EXIT_SUCCESS);
}


void handle_process(const char *path){ 

	//loading program instructions into the process
	if(execve(path, NULL, NULL) == -1){
		perror("Error loading instructions\n");
		return;
	}
}
