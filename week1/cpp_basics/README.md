# Week 1 — C++ for GPU Programming

Not general C++. The specific subset you need to read CUDA code without panicking.

## Checklist — what you can do after this section

- [ ] Read a CUDA kernel and identify: launch syntax, thread indexing, shared memory
- [ ] Explain why `int* p = new int[n]` vs `int arr[n]` matters for GPU memory
- [ ] Explain the cache line (64 bytes) and why it maps to GPU memory coalescing
- [ ] Write a function template and instantiate it for float and double
- [ ] Implement a thread-safe data structure with mutex + condition_variable

---

## Exercise 1 — `memory_leak.cpp`

Write a program that:
1. Allocates a 2D matrix as `int**` (array of pointers, malloc/new)
2. Fills it with values
3. Deliberately leaks memory (skip delete)
4. Run with valgrind: `valgrind --leak-check=full ./memory_leak`
5. Fix the leak, re-run, verify "0 bytes in 0 blocks" lost

**Why it matters:** CUDA device memory is manual (`cudaMalloc` / `cudaFree`). Leaks are your problem.

---

## Exercise 2 — `matrix_rowcol.cpp`

Write a program that:
1. Allocates a 2000×2000 float matrix (flat array, row-major)
2. Sums all elements iterating **row by row** — time it
3. Sums all elements iterating **column by column** — time it
4. Print the ratio: col-major should be ~5-10x slower

```cpp
#include <chrono>
auto start = std::chrono::high_resolution_clock::now();
// ... your loop ...
auto end = std::chrono::high_resolution_clock::now();
double ms = std::chrono::duration<double, std::milli>(end - start).count();
```

**Why it matters:** cache locality is the CPU version of GPU memory coalescing. Same mental model.

---

## Exercise 3 — `typed_vector.cpp`

Implement a minimal typed vector (no STL):
```cpp
template<typename T>
class Vec {
    T* data;
    size_t size, capacity;
public:
    Vec();
    ~Vec();
    void push_back(const T& val);
    T& operator[](size_t i);
    size_t len() const;
};
```

**Why it matters:** CUDA kernel code uses template parameters everywhere (`template<int BLOCK_SIZE>`).

---

## Exercise 4 — `thread_safe_queue.cpp`

Implement a thread-safe queue:
```cpp
template<typename T>
class TSQueue {
    std::queue<T> q;
    std::mutex mtx;
    std::condition_variable cv;
public:
    void push(T val);
    T pop();  // blocks if empty
};
```

Test it with 2 producer threads and 1 consumer thread.

**Why it matters:** vLLM's scheduler is essentially a thread-safe queue of requests. Also likely to appear in a NVIDIA coding interview.

---

## Exercise 5 — Read a real CUDA file

Open `vllm/csrc/attention/attention_kernels.cu` on GitHub.

In `notes/cuda_reading_log.md`, write:
- What does `__global__` mean?
- What does `blockIdx.x * blockDim.x + threadIdx.x` compute?
- Find a `__shared__` declaration — what is it storing?
- Find a template parameter — what does it control?
- What is `cudaLaunchKernel` equivalent to in Python?

You don't need to understand the full algorithm. You need to not be intimidated by it.

---

## Results Log

| Exercise | Completed | Notes |
|----------|-----------|-------|
| memory_leak.cpp | ⬜ | |
| matrix_rowcol.cpp | ⬜ | Row: ___ ms, Col: ___ ms, Ratio: ___ |
| typed_vector.cpp | ⬜ | |
| thread_safe_queue.cpp | ⬜ | |
| CUDA file reading | ⬜ | |
