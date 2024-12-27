#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "util.h"
#include "geometry.h"
#include "algo.h"

//A COMMENTER SI TU UTILISE LINUX!!!
#include <windows.h>

int main(int argc, char *argv[]) {
	if (argc != 2)
		ShowMessage("expe:main: invalid number of arguments", 1);

	char * input_filename = argv[1];

	LARGE_INTEGER start, end, frequence;
	QueryPerformanceFrequency(&frequence);

	struct list_t * segments = load_segments(input_filename);
	struct list_t * intersections;

	//start = clock();
	QueryPerformanceCounter(&start);
	intersections = all_pairs(segments);
	//end = clock();
	QueryPerformanceCounter(&end);
	//double cpu_time_used0 = ((double) (end - start)) / CLOCKS_PER_SEC;
	double cpu_time_used0 = (double)(end.QuadPart - start.QuadPart) / frequence.QuadPart;
	delete_list(intersections, free);

	//start = clock();
	QueryPerformanceCounter(&start);
	//intersections = BentleyOttmann(segments);
	//end = clock();
	QueryPerformanceCounter(&end);
	double cpu_time_used1 = (double)(end.QuadPart - start.QuadPart) / frequence.QuadPart;
	delete_list(intersections, free);

	delete_list(segments, free_segment);

	printf("%lf %lf	", cpu_time_used0, cpu_time_used1);

	return EXIT_SUCCESS;
}