#include <stdio.h>

int main(int argc, char *argv[]){
	if (argc < 2){
		fprintf(stderr, "usage: ./printarg arg");
	}

	printf("you wrote %s\n", argv[1]);
}
