#include <iostream>

using namespace std;

// Matrix dimensions
const int ROWS = 20480;
const int COLS = 4096;

// Global matrix: each row occupies exactly 4096 bytes
char matrix[ROWS][COLS];

int main() {
    cout << "Matrix size: " << sizeof(matrix) / (1024 * 1024)
    << " MB" << endl;

    return 0;
}