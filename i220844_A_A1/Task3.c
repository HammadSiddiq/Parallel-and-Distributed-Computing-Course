#include <stdio.h>
#include <omp.h>

int main()
{
	int array1[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13,14, 15, 16};
	int array2[16] = {16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1};

	int result[16];

	// Part 1: Unparallelized code provided by default

	printf("Result for unparallelized code provided by default:\n");

	for (int i = 0; i < 16; i++)
	{
		result[i] = array1[i] + array2[i];
	}

	for (int i = 0; i < 16; i++)
	{ 
		printf("%d ", result[i]);
	}

	printf("\n");
	printf("\n");

	// Part 2: Code written with half the threads compared to task 2

	printf("Result for code written with half the threads compared to task 2\n");

	#pragma omp parallel for num_threads(8)

	for (int i = 0; i < 16; i++)
	{ 
		result[i] = array1[i] + array2[i];
	}


	for (int i = 0; i < 16; i++)
	{ 
		printf("%d ", result[i]);
	}

	printf("\n");
}