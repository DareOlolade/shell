#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "builtin.h"

// Uses the chdir() system call to change directory in the shell
int builtin_change_directory(char **args){
	if(chdir(args[1]) < 0){
		perror("chdir");
		return 1;
	}

	return 0;
}

// Gives manual on how to use the shell
int builtin_help(char **args){

	printf("***********************************************************\n");
	printf("This shell is a shell built by Dare Idunuoluwa ololade\n");
	printf("To use this shell run by using ./shell\n");
	printf("Builtin commands include cd, %s and exit\n", args[0]);
	printf("Type 'cd' to change directory\n");
	printf("Type 'exit' to leave shell\n");
	printf("***********************************************************\n");
	return 0;
}

// Exit the program
int builtin_exit(char **args){
	printf("Thanks for using my shell\n");
	printf("%sing....\n", args[0]);
	exit(EXIT_SUCCESS);
	return 0;
}


