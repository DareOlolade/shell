#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// For working with directories
#include <sys/types.h>
#include <dirent.h>

// Contain function prototypes and struct definitions
#include "builtin.h"

// Uses the chdir() system call to change directory in the shell
int builtin_change_directory(char **args){
	if(chdir(args[1]) < 0){
		perror("chdir");
		return 1;
	}

	return 0;
}


/*
** Uses the opendir, readdir and closedir to read and
** list a directory content
*/
int builtin_ls(char **args){
	DIR *directory;
	struct dirent *directory_content;
	
	if(!args[1]){
		if((directory = opendir(".")) == NULL){
			perror("opendir");
			return 1;
		}
	}else{
		if((directory = opendir(args[1])) == NULL){
			perror("opendir");
			return 1;
		}
	}

	while((directory_content = readdir(directory)) != NULL){
		printf(BLUE "%s\n", directory_content->d_name);
	}

	closedir(directory);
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


