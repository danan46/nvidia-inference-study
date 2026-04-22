#include <iostream>

int **alloc_matrix(int rows, int cols) {
    int **m = new int*[rows];
    for (int i = 0; i < rows; ++i) {
        m[i] = new int[cols];
    }
    return m;
}

void fill_matrix(int **m, int rows, int cols) {
    for (int i = 0; i<rows; i++){
        for(int j=0; j<cols; j++){
            m[i][j] = i+j;
        }
    }
}

void free_matrix(int **m, int rows) {
    for (int i=0; i<rows; i++){
        delete[] m[i];
    }
    delete[] m;
}

int main(){
    int rows = 1000;
    int cols = 1000;

    int **m=alloc_matrix(rows, cols);
    fill_matrix(m, rows, cols);
    std::cout << m[0][0] << std::endl;
    std::cout << m[999][999] << std::endl;
    free_matrix(m, rows);
}