# NVIDIA DL Inference — 4-Week Study Plan

Personal learning repo targeting Senior Deep Learning Software Engineer, Inference @ NVIDIA.

## Stack
CUDA · OpenAI Triton · vLLM · SGLang · FlashInfer · PyTorch Inference · NCCL

## Repo Structure

```
nvidia-inference-study/
├── week1/
│   ├── cpp_basics/          # Memory, pointers, templates, cache locality
│   └── pytorch_inference/   # torch.compile, quantization, profiling
├── week2/
│   ├── cuda_kernels/        # Vector add → matmul → reduction
│   └── triton_kernels/      # Fused ops, softmax, attention sketch
├── week3/
│   ├── vllm_dive/           # PagedAttention, KV cache, continuous batching
│   ├── sglang_dive/         # RadixAttention, structured generation
│   └── benchmarks/          # Throughput / latency / TTFT comparisons
├── week4/
│   ├── multi_gpu/           # Tensor parallelism, pipeline parallelism, NCCL
│   └── interview_prep/      # Design questions, C++ coding exercises
├── portfolio/
│   ├── inference_server/    # FastAPI + PyTorch + benchmarks (portfolio piece 1)
│   └── benchmark_harness/   # vLLM vs SGLang comparison tool (portfolio piece 2)
├── notes/
│   ├── papers.md            # Paper notes (PagedAttention, FlashAttn, SGLang...)
│   └── daily_log.md         # Daily progress log
└── scripts/
    └── setup.md             # WSL2 environment setup guide
```

## Progress Tracker

| Week | Focus | Status |
|------|-------|--------|
| W1 | C++ survival + PyTorch inference | 🔄 In progress |
| W2 | GPU arch + CUDA + Triton | ⬜ Pending |
| W3 | vLLM + SGLang deep dive | ⬜ Pending |
| W4 | Multi-GPU + interview prep | ⬜ Pending |

## Portfolio Pieces

| # | Name | Status | Link |
|---|------|--------|------|
| 1 | FastAPI inference server with benchmarks | ⬜ | — |
| 2 | vLLM vs SGLang benchmark harness | ⬜ | — |

## Open Source Contributions

| Repo | PR/Issue | Description | Status |
|------|----------|-------------|--------|
| vLLM | — | — | ⬜ |

## Key Resources

| Topic | Link |
|-------|------|
| GPU Puzzles (Sasha Rush) | https://github.com/srush/GPU-Puzzles |
| Triton Tutorials | https://triton-lang.org/main/getting-started/tutorials/ |
| CUDA Mode Lectures | https://github.com/cuda-mode/lectures |
| PagedAttention paper | https://arxiv.org/abs/2309.06180 |
| SGLang paper | https://arxiv.org/abs/2312.07104 |
| FlashAttention-2 paper | https://arxiv.org/abs/2205.14135 |
| Megatron-LM paper | https://arxiv.org/abs/1909.08053 |
