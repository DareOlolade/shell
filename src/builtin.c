#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

// For working with directories
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>

// Contain function prototypes and struct definitions
#include "builtin.h"

// Uses the chdir() system call to change directory in the shell
int builtin_change_directory(char **args){
	// Verifying input
	if (args[0] == NULL){
		return 1;
	}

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
	// Verifying input
	if (args[0] == NULL){
		return 1;
	}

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

int builtin_pwd(char **args){
	// Verifying input
	if (args[0] == NULL){
		return 1;
	}

	size_t dirbuf_size = 64;
	char dirbuf[dirbuf_size];
	char *dirname;

	if ((dirname = getcwd(dirbuf, dirbuf_size)) == NULL){
		perror("getcwd");
		return 1;
	}

	printf("%s\n", dirname);
	return 0;
}

// Uses the mkdir syscall to create a directory
int builtin_mkdir(char **args){
	// Verifying input
	if (args[1] == NULL){
		return 1;
	}

	if (mkdir(args[1], S_IRWXU) < 0){
		perror("mkdir");
		return 1;
	}
	return 0;
}
	
// Removes unopened file from the file system
int builtin_rm(char **args){
	// Verifying input
	if (args[1] == NULL){
		return 1;
	}

	if (unlink(args[1]) < 0){
		perror("unlink");
		return 1;
	}
	return 0;
}


// Removes empty directory
int builtin_rmdir(char **args){
	// Verifying input
	if(args[1] == NULL){
		return 1;
	}

	if (rmdir(args[1]) == -1){
		perror("rmdir");
		return 1;
	}
	return 0;
}

// Creates file
int builtin_touch(char **args){
	//verifying input
	if (args[1] == NULL){
		return 1;
	}

	int fd;
	if((fd = open(args[1], O_CREAT, S_IRWXU | S_IRWXG | S_IRWXO)) < 0){
		perror("open");
		return 1;
	}

	close(fd);
	return 0;
}

// Gives manual on how to use the shell
int builtin_help(char **args){
	// Verifying input
	if (args[0] == NULL){
		return 1;
	}

	printf("***********************************************************\n");
	printf("This shell is a shell built by Dare Idunuoluwa ololade\n");
	printf("To use this shell run by using ./shell\n");
	printf("Builtin commands include cd, help and exit\n");
	printf("Type 'cd' to change directory\n");
	printf("Type 'exit' to leave shell\n");
	printf("***********************************************************\n");
	return 0;
}

// Exit the program
int builtin_exit(char **args){
	// Verifying input
	if (args[0] == NULL){
		return 1;
	}

	printf("Thanks for using my shell\n");
	printf("exiting....\n");
	exit(EXIT_SUCCESS);
	return 0;
}


