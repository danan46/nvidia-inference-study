# Week 3 — vLLM Deep Dive

## Checklist
- [ ] Can trace a request from API endpoint to CUDA kernel (see interview Q4)
- [ ] Understand the block manager: physical vs logical blocks
- [ ] Run experiments: KV cache utilization at different batch sizes
- [ ] Understand: what happens when KV cache is full? (preemption)
- [ ] Find and read one non-trivial function in the C++ attention kernel

## Key Files to Read (vllm GitHub)
- `vllm/engine/async_llm_engine.py` — request lifecycle
- `vllm/core/scheduler.py` — scheduling logic
- `vllm/core/block_manager.py` — PagedAttention memory management
- `vllm/worker/model_runner.py` — actual model execution
- `vllm/csrc/attention/attention_kernels.cu` — C++ kernel

## Experiments

| Experiment | Result | Notes |
|------------|--------|-------|
| Baseline throughput (fp16, batch=1) | | |
| Throughput at batch=8 | | |
| Effect of --max-model-len on VRAM | | |
| Speculative decoding enabled | | |
