/* matrix.cpp
*
* This program compares the execution times of reading and writing a 
* large character matrix in row-major and column-major order.
*
* Each operation is performed 10 times, and its average
* execution time is calculated using clock_gettime().
*
* The experiment examines how memory access patterns
* affect performance.
*/

#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

// Matrix dimensions
const int ROWS = 20480;
const int COLS = 4096;

// Stores the result of read operations.
// Volatile makes assignments to this variable observable which helps
// prevent the compiler from eliminating the reads.
volatile unsigned long long readResult = 0;

// Global matrix occupies 80 MB of memory
// Each row contains 4096 characters (one 4096 byte page)
// Global storage is used because the matrix is too big for the typical stack
// memory limits.
char matrix[ROWS][COLS];

// Write a character to every element in row-major order.
void writeRow() {
    // Write to each element in row-major order
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            matrix[row][col] = 'A';
        }
    }
}

// Writes a character to every element in column-major order.
void writeCol() {
    // Write to each element in column-major order
    for (int col = 0; col < COLS; col++) {
        for (int row = 0; row < ROWS; row++) {
            matrix[row][col] = 'B';
        }
    }
}

// Reads all elements row-by-row and returns their sum.
unsigned long long readRow() {
    // Read every element in row-major order.
    unsigned long long total = 0;

    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            total += static_cast<unsigned char>(matrix[row][col]);
        }
    }
    return total;
}

// Reads all elements column-by-column and returns their sum.
unsigned long long readCol() {
    // Read every element in column-major order.
    unsigned long long total = 0;

    for (int col = 0; col < COLS; col++) {
        for (int row = 0; row < ROWS; row++) {
            total += static_cast<unsigned char>(matrix[row][col]);
        }
    }
    return total;
}

double elapsedSeconds(const timespec& start, const timespec& end) {
    // Calculate the time difference in seconds.
    double seconds = end.tv_sec - start.tv_sec;
    double nanoseconds = end.tv_nsec - start.tv_nsec;

    return seconds + nanoseconds / 1000000000.0;
}


int main()
{
    const int RUNS = 10;

    // Store the execution times for each experiment.
    double writeRowTimes[RUNS];
    double writeColTimes[RUNS];
    double readRowTimes[RUNS];
    double readColTimes[RUNS];

    timespec start, end;

    cout << "Matrix size: " << sizeof(matrix) / (1024 * 1024) << " MiB" << endl;

    // Initialize the matrix and touch its memory pages
    // before beginning the measured experiments.
    writeRow();

    // Repeat all four operations 10 times.
    for (int run = 0; run < RUNS; run++) {
        // Experiment 1: Write Row
        clock_gettime(CLOCK_MONOTONIC, &start);
        writeRow();
        clock_gettime(CLOCK_MONOTONIC, &end);

        writeRowTimes[run] = elapsedSeconds(start, end);

        // Experiment 2: Write Col
        clock_gettime(CLOCK_MONOTONIC, &start);
        writeCol();
        clock_gettime(CLOCK_MONOTONIC, &end);

        writeColTimes[run] = elapsedSeconds(start, end);

        // Experiment 3: Read Row
        clock_gettime(CLOCK_MONOTONIC, &start);
        readResult = readRow();
        clock_gettime(CLOCK_MONOTONIC, &end);

        readRowTimes[run] = elapsedSeconds(start, end);

        // Experiment 4: Read Col
        clock_gettime(CLOCK_MONOTONIC, &start);
        readResult = readCol();
        clock_gettime(CLOCK_MONOTONIC, &end);

        readColTimes[run] = elapsedSeconds(start, end);

        // Print progress outside the measured operations.
        cout << "Run " << run + 1 << " of " << RUNS << " completed." << endl;
    }

    // Calculate the total time for each operation.
    double writeRowTotal = 0.0;
    double writeColTotal = 0.0;
    double readRowTotal = 0.0;
    double readColTotal = 0.0;

    for (int i = 0; i < RUNS; i++) {
        writeRowTotal += writeRowTimes[i];
        writeColTotal += writeColTimes[i];
        readRowTotal += readRowTimes[i];
        readColTotal += readColTimes[i];
    }

    // Print individual results.
    cout << fixed << setprecision(6);

    cout << "\nIndividual Results (seconds)\n";
    cout << "Run\tWrite Row\tWrite Col\tRead Row\tRead Col\n";

    for (int i = 0; i < RUNS; i++) {
        cout << i + 1 << "\t"
             << writeRowTimes[i] << "\t"
             << writeColTimes[i] << "\t"
             << readRowTimes[i] << "\t"
             << readColTimes[i] << endl;
    }

    // Print averages.
    cout << "\nAverage Execution Times (seconds)\n";

    cout << "Write Row: " << writeRowTotal / RUNS << endl;

    cout << "Write Col: " << writeColTotal / RUNS << endl;

    cout << "Read Row: " << readRowTotal / RUNS << endl;

    cout << "Read Col: " << readColTotal / RUNS << endl;

    return 0;
}
