#include <iostream>
#include <chrono>

int N = 4000;

float* alloc_flat_matrix(){
    return new float[N*N];
}

void dealloc_flat_matrix(float* m){
    delete[] m;
}

void fill_flat_matrix(float* m){
    for (int i=0; i<N; i++){
        for (int j=0; j<N; j++){
            m[i*N+j] = i+j;
        }
    }
}

double sum_with_patternA(float* m){
    auto t0 = std::chrono::high_resolution_clock::now();
    float sum = 0.0f;
    for (int i=0; i<N; i++){
        for (int j=0; j<N; j++){
            sum += m[i*N+j];
        }
    }
    auto t1 = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    std::cout << "Sum Pattern A: " << sum << std::endl;
    return ms;
}

double sum_with_patternB(float* m){
    auto t0 = std::chrono::high_resolution_clock::now();
    float sum = 0.0f;
    for (int j=0; j<N; j++){
        for (int i=0; i<N; i++){
            sum += m[i*N+j];
        }
    }
    auto t1 = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    std::cout << "Sum Pattern B: " << sum << std::endl;
    return ms;
}

int main() {
    float *m= alloc_flat_matrix();
    fill_flat_matrix(m);
    double timeA = sum_with_patternA(m);
    double timeB = sum_with_patternB(m);
    std::cout << "Time with pattern A: " << timeA << " ms" << std::endl;
    std::cout << "Time with pattern B: " << timeB << " ms" << std::endl;
    dealloc_flat_matrix(m);
}