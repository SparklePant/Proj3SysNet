#include <iostream>

using namespace std;

// Matrix dimensions
const int ROWS = 20480;
const int COLS = 4096;

// Global matrix: each row occupies exactly 4096 bytes
char matrix[ROWS][COLS];

void writeRow() {
    // Write to each element in row-major order
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            matrix[row][col] = 'A';
        }
    }
}

void writeCol() {
    // Write to each element in column-major order
    for (int col = 0; col < COLS; col++) {
        for (int row = 0; row < ROWS; row++) {
            matrix[row][col] = 'B';
        }
    }
}

int main() {
    cout << "Matrix size: " << sizeof(matrix) / (1024 * 1024)
    << " MB" << endl;

    writeRow();
    cout << "Write Row Done." << endl;

    writeCol();
    cout << "Write Col Done." << endl;

    return 0;
}