# Week 4 — Multi-GPU: Tensor Parallelism, Pipeline Parallelism, NCCL

## Checklist
- [ ] Explain tensor parallelism: how is the attention layer split?
- [ ] Explain pipeline parallelism: what is a bubble and why does it occur?
- [ ] Explain 1F1B scheduling and how it reduces bubble ratio
- [ ] Understand what NCCL AllReduce does and when it is called in a TP transformer
- [ ] Run vLLM with tensor_parallel_size=2 (if 2 GPUs available) or read the code path

## Key Concepts

### Tensor Parallelism (Megatron style)
- Split QKV weight matrices column-wise across GPUs
- Each GPU computes attention for a subset of heads
- AllReduce after: sum partial results across GPUs
- Communication per layer: 2 AllReduces (attention + MLP)

### Pipeline Parallelism
- Split transformer layers across GPUs (GPU0: layers 0-11, GPU1: layers 12-23)
- Communication: point-to-point activation passing between stages
- Bubble: GPUs are idle during pipeline fill and drain
- 1F1B: interleave forward and backward microbatches to reduce idle time

### NCCL
- AllReduce: sum (or avg) a tensor across all GPUs — used in TP
- AllGather: each GPU gets the full tensor — used in sequence parallelism
- Broadcast: one GPU sends to all — used for weight initialization
- NVLink >> PCIe for bandwidth: critical for TP across GPUs on same node
