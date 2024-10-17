#include "util.h"

#include <stdio.h>
#include <stdlib.h>

void ShowMessage(char * msg, int interrupt) {
	fprintf(stderr, "%s\n", msg);
	if (interrupt) {
		fprintf(stderr, "An error has occurred. The execution of the program will be interrupted!\n");
		exit(EXIT_FAILURE);
	}
}
