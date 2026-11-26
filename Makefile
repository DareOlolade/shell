CC = gcc
CFLAGS = -Wall -Wextra -Werror 

shell: shell.c
	@echo "Compiling shell"
	${CC} ${CFLAGS} shell.c -o shell
