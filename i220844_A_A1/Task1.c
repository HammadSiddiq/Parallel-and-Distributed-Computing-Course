#include <stdio.h>
#include <omp.h>

int main()
{

    int totalThreads = 0;

    printf("The parallel code provided by default is running...\n");
    #pragma omp parallel
    {
        if (omp_get_thread_num() == 0)
        totalThreads = omp_get_num_threads();

        int thread_id = omp_get_thread_num();
        printf("Hello, World! This is thread %d\n", thread_id);
    }


    printf("Parallel code converted to serial code is running...\n");

    for (int i = 0; i < totalThreads; i++)
    {
        printf("Hello, World! This is thread %d\n", i);
    }

    return 0;
}