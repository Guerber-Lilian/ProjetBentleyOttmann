#include <stdio.h>
#include <stdlib.h>

#include "util.h"

int main(int argc, char * argv[]) {
	if (argc != 3)
		ShowMessage("The program", 1);

	int a = atoi(argv[1]);
	int b = atoi(argv[2]);
	if (a > 5000 || b > 5000)
		ShowMessage("The value of the parameter is too high", 1);

	printf("max(%d,%d)=%d\n", a, b, max(a, b));

	return EXIT_SUCESS;
}
