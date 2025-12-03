#include <stdio.h>
#include <mpi.h>

int main(int argc, char* argv[]) {
    int rank, size;
    const int total_elements = 16;
    const int chunk_size = 4;
    int data[total_elements];
    int recv_buffer[chunk_size];

    MPI_Init(&argc, &argv);                
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);  
    MPI_Comm_size(MPI_COMM_WORLD, &size);  

    if (size != 4) {
        if (rank == 0)
            printf("Please run with 4 processes.\n");
        MPI_Finalize();
        return 0;
    }

    // Initialize data in process 0
    if (rank == 0) {
        for (int i = 0; i < total_elements; i++)
            data[i] = i + 1;  // Fill with values 1 to 16
    }

    // Scatter data to all processes
    MPI_Scatter(data, chunk_size, MPI_INT, recv_buffer, chunk_size, MPI_INT, 0, MPI_COMM_WORLD);

    // Each process multiplies its data by 2
    for (int i = 0; i < chunk_size; i++)
        recv_buffer[i] *= 2;

    // Gather the modified data back to root
    MPI_Gather(recv_buffer, chunk_size, MPI_INT, data, chunk_size, MPI_INT, 0, MPI_COMM_WORLD);

    // Process 0 prints the final array
    if (rank == 0) {
        printf("Final array after gathering:\n");
        for (int i = 0; i < total_elements; i++)
            printf("%d ", data[i]);
        printf("\n");
    }

    MPI_Finalize();
    return 0;
}
