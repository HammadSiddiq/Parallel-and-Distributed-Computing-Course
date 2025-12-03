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

	// Part 2: Code with the array addition done in parallel

	printf("Result for code with the array addition done in parallel:\n");

	#pragma omp parallel for num_threads(16)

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


	// Part 3: Code with master thread executing the print statement

	printf("Result for code with master thread executing the print statement:\n");

	#pragma omp parallel num_threads(16)
	{

		#pragma omp for
		for (int i = 0; i < 16; i++)
		{ 
			result[i] = array1[i] + array2[i];
		}

		if (omp_get_thread_num() == 0)
		{
			for (int i = 0; i < 16; i++)
			{ 
				printf("%d ", result[i]);
			}
		}
	}

	printf("\n");
}