# Compiler and compiler args
CC = gcc
CFLAGS = -Wall -Wextra -Werror 

# All source file needed for compilation
SRC= \
     src/shell.c \
     src/shell.h \
     src/main.c \
     src/builtin.c \
     src/builtin.h

# Name of output file
TARGET = ./src/shell

# Default
shell: ${SRC} 
	@echo "Compiling shell"
	@${CC} ${CFLAGS} ${SRC} -o ${TARGET} 

clean: 
	rm -f ./src/shell
