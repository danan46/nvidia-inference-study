# Week 2 — OpenAI Triton Kernels

## Progression
vector_add.py → fused_softmax.py → matmul.py → fused_add_relu.py

## Checklist
- [ ] Understand: @triton.jit, tl.program_id, tl.load, tl.store
- [ ] Write a fused kernel and benchmark it vs PyTorch unfused
- [ ] Understand the tiling model (how Triton maps to GPU blocks)
- [ ] Read FlashAttention-2 intro and connect it to Triton tiling

## Key Concepts
- `tl.program_id(axis)` = blockIdx in CUDA
- `tl.arange(0, BLOCK_SIZE)` = thread indices within the block
- Triton auto-tunes: `@triton.autotune(configs=[...])` tries multiple configs
- `tl.load(ptr + offsets, mask=mask, other=0.0)` = guarded memory load

## Resources
- Official tutorials: https://triton-lang.org/main/getting-started/tutorials/
- GPU Puzzles (prerequisite): https://github.com/srush/GPU-Puzzles
