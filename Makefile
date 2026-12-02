CC = gcc
CFLAGS = -Wall -Wextra -Werror 

shell: src/shell.c
	@echo "Compiling shell"
	${CC} ${CFLAGS} src/shell.c -o ./src/shell

clean: 
	rm -f ./src/shell
