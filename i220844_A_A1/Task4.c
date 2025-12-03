#include <stdio.h>
#include <omp.h>

int main()
{
    int array1[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
    int array2[16] = {16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    int result1 = 0, result2 = 0;

    // Part 1: Unparallelized code provided initially

    printf("Result for unparallelized code provided initially\n");

    for (int i = 0; i < 16; i++)
    { 
        result1 += array1[i];
    }

    if (result1 > 10)
    { 
        result2 = result1;
        for (int i = 0; i < 16; i++)
        { 
            result2 += array2[i];
        }
    }
    printf("%d\n", result2);
    printf("\n");

    result1 = 0;
    result2 = 0;

    // Part 2: Parallelized using 16 threads

    printf("Result for parallelized using 16 threads\n");

    #pragma omp parallel num_threads(16)
    {
        #pragma omp for reduction(+: result1)
        for (int i = 0; i < 16; i++)
        { 
            result1 += array1[i];
        }
    }

    if (result1 > 10)
    { 
        result2 = result1;

        #pragma omp parallel num_threads(16)
        {
            #pragma omp for reduction(+: result2)
            for (int i = 0; i < 16; i++)
            { 
                result2 += array2[i];
            }
        }
    }

    printf("%d\n", result2);
    printf("\n");

    result1 = 0;
    result2 = 0;

    // Part 3: Parallelized code with reduction() clause using atomic
    
    printf("Result for parallelized code with reduction() clause using atomic\n");


    #pragma omp parallel num_threads(16)
    {
        #pragma omp for
        for (int i = 0; i < 16; i++)
        { 
            #pragma omp atomic
            result1 += array1[i];
        }
    }

    if (result1 > 10)
    { 
        result2 = result1;

        #pragma omp parallel num_threads(16)
        {
            #pragma omp for
            for (int i = 0; i < 16; i++)
            {    
                #pragma omp atomic
                result2 += array2[i];
            }
        }
    }

    printf("%d\n", result2);

    return 0;
}