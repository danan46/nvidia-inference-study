#include <iostream>

template<typename T>
class Vec {
    T* data;
    size_t size;
    size_t capacity;

public:
    Vec() {
        size = 0;
        capacity = 4;  // initial capacity
        data = new T[capacity];
    }
    ~Vec() {
        delete[] data;
    }
    void push_back(const T& val) {
        if (size == capacity) {
            // Need to reallocate
            capacity *= 2;
            T* new_data = new T[capacity];
            for (size_t i = 0; i < size; i++) {
                new_data[i] = data[i];
            }
            delete[] data;
            data = new_data;
        }
        data[size++] = val;
    }
    T& operator[](size_t i) {
        return data[i];
    }
    size_t len() const {
        return size;
    }
};

int main() {
    Vec<int> v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    v.push_back(40);
    v.push_back(50);  // forces at least one reallocation if initial capacity is small

    std::cout << "len: " << v.len() << "\n";
    for (size_t i = 0; i < v.len(); i++)
        std::cout << v[i] << " ";
    std::cout << "\n";
}
