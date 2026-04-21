# Week 2 — CUDA Kernels

## Progression
vector_add.cu → matmul_naive.cu → matmul_tiled.cu → reduction.cu

## Checklist
- [ ] Compile and run your first CUDA kernel
- [ ] Explain: warp, block, grid — and how they map to physical SMs
- [ ] Profile a kernel with nsys and read the timeline
- [ ] Measure arithmetic intensity and determine: memory-bound or compute-bound?
- [ ] Fix one memory coalescing issue and quantify the speedup

## Compile Commands
```bash
# Basic
nvcc -o vector_add vector_add.cu
# Optimized (check your GPU arch: RTX 4090=sm_89, A100=sm_80, RTX 3090=sm_86)
nvcc -O3 -arch=sm_89 -o matmul matmul_tiled.cu
# Profile
nsys profile --stats=true ./matmul
```

## Results Log

| Kernel | Config | Time (ms) | Bandwidth (GB/s) | Bound |
|--------|--------|-----------|-----------------|-------|
| matmul naive | | | | |
| matmul tiled | | | | |
