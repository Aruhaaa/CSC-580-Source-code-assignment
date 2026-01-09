/* CSC580 Group Project - MPI Approach
   Filename: mpi_sales_analysis.c
   Compile: mpicc mpi_sales_analysis.c -o mpi_sales
   Run: mpirun -np 4 ./mpi_sales
*/

#include <stdio.h>
#include <mpi.h>
#include <float.h> // For DBL_MAX and DBL_MIN

#define ROWS 10
#define COLS 5

int main(int argc, char** argv) {
    int rank, size, i;
    double start_time, end_time;

    // Initialize MPI Environment 
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    start_time = MPI_Wtime();
    // Hardcoded 10x5 Dataset from sales_data.csv
    // Columns: [0]Sales_Amount, [1]Qty, [2]Unit_Cost, [3]Unit_Price, [4]Discount
    double data[ROWS][COLS] = {
       {5053.97, 18.00, 152.75, 267.22, 0.09},  // T1
        {4384.02, 17.00, 3816.39, 4209.44, 0.11}, // T2
        {4631.23, 30.00, 261.56, 371.40, 0.20},  // T3
        {2167.94, 39.00, 4330.03, 4467.75, 0.02}, // T4
        {3750.20, 13.00, 637.37, 692.71, 0.08},  // T5
        {3761.15, 32.00, 900.79, 1106.51, 0.21}, // T6
        {618.31, 29.00, 2408.81, 2624.09, 0.14}, // T7
        {7698.92, 46.00, 3702.51, 3964.65, 0.12}, // T8
        {4223.39, 30.00, 738.06, 1095.45, 0.05}, // T9
        {8239.58, 18.00, 2228.35, 2682.34, 0.13}  // T10
    
    };

    // Local variables for calculation
    double local_max_sales = -1.0;     // Start very low
    double local_min_cost = DBL_MAX;   // Start very high

    // Cyclic Distribution Loop
    // Each process checks specific rows based on its Rank
    for (i = rank; i < ROWS; i += size) {
        // Check Max Sales (Column 0)
        if (data[i][0] > local_max_sales) {
            local_max_sales = data[i][0];
        }
        // Check Min Unit Cost (Column 2)
        if (data[i][2] < local_min_cost) {
            local_min_cost = data[i][2];
        }
        printf("Rank %d processing Row %d\n", rank, i); // Optional: Visualization
    }

    // Global variables to store the final result
    double global_max_sales;
    double global_min_cost;

    // Reduce all local max values to the global max (Operation: MPI_MAX) 
    MPI_Reduce(&local_max_sales, &global_max_sales, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    // Reduce all local min values to the global min (Operation: MPI_MIN) 
    MPI_Reduce(&local_min_cost, &global_min_cost, 1, MPI_DOUBLE, MPI_MIN, 0, MPI_COMM_WORLD);

    end_time = MPI_Wtime();
    // Master Process prints the output
    if (rank == 0) {
        printf("--------------------------------------------------\n");
        printf("MPI PARALLEL PROCESSING RESULT\n");
        printf("--------------------------------------------------\n");
        printf("Total Processes Used: %d\n", size);
        printf("Highest Sales Amount Found: %.2f\n", global_max_sales);
        printf("Lowest Unit Cost Found:     %.2f\n", global_min_cost);
        printf("Execution Time (Processes: %d): %f seconds\n", size, end_time - start_time);
        printf("--------------------------------------------------\n");
    }

    // Finalize MPI Environment 
    MPI_Finalize();
    
    return 0;
}