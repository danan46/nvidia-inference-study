#include <iostream>
#include <cstring>

// Allocates a 2D matrix as array of pointers
int** alloc_matrix(int rows, int cols) {
    int** m = new int*[rows];
    for (int i = 0; i < rows; i++)
        m[i] = new int[cols];
    return m;
}

void fill_matrix(int** m, int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            m[i][j] = i * cols + j;
}

void print_corner(int** m) {
    std::cout << "Corner values: "
              << m[0][0] << " " << m[0][1] << " "
              << m[1][0] << " " << m[1][1] << "\n";
}

// TODO: implement this to free the matrix properly
void free_matrix(int** m, int rows) {
    // your code here
}

int main() {
    const int ROWS = 1000, COLS = 1000;
    int** mat = alloc_matrix(ROWS, COLS);
    fill_matrix(mat, ROWS, COLS);
    print_corner(mat);

    // Comment/uncomment this to toggle the leak
    // free_matrix(mat, ROWS);

    std::cout << "Done.\n";
    return 0;
}