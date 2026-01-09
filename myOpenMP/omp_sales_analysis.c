/* CSC580 Group Project - OpenMP Approach
   Filename: omp_sales_analysis.c
   Compile: gcc omp_sales_analysis.c -o omp_sales -fopenmp
   Run: ./omp_sales
*/

#include <stdio.h>
#include <omp.h> // Include OpenMP header 
#include <float.h> 

#define ROWS 10
#define COLS 5

int main() {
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

    double max_sales = -1.0;
    double min_cost = DBL_MAX;
    int i;
    // Start Timer 
    double start_time = omp_get_wtime();

    // Set the number of threads (Optional, can be set via env var)
    omp_set_num_threads(8);

    printf("Starting OpenMP Parallel Region...\n");

    // Parallel For Loop with Reduction 
    // reduction(max:max_sales) ensures thread-safe update of the maximum value
    // reduction(min:min_cost) ensures thread-safe update of the minimum value
    #pragma omp parallel for reduction(max:max_sales) reduction(min:min_cost)
    for (i = 0; i < ROWS; i++) {
        // Get current thread ID for demonstration
        int thread_id = omp_get_thread_num();
        // printf("Thread %d processing Row %d\n", thread_id, i); 

        // Check Max Sales (Column 0)
        if (data[i][0] > max_sales) {
            max_sales = data[i][0];
        }

        // Check Min Unit Cost (Column 2)
        if (data[i][2] < min_cost) {
            min_cost = data[i][2];
        }
    }
    // Stop Timer 
    double end_time = omp_get_wtime();
    // Output Results
    printf("--------------------------------------------------\n");
    printf("OPENMP PARALLEL PROCESSING RESULT\n");
    printf("--------------------------------------------------\n");
    printf("Highest Sales Amount Found: %.2f\n", max_sales);
    printf("Lowest Unit Cost Found:     %.2f\n", min_cost);
    printf("Execution Time (Threads: %d): %f seconds\n", omp_get_max_threads(), end_time - start_time);
    printf("--------------------------------------------------\n");

    return 0;
}