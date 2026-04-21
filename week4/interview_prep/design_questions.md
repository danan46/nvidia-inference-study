# Interview Design Questions — NVIDIA Inference Role

Answer each question in writing **before** looking at hints. Then refine.
The goal is to answer fluently, from memory, in ~2 minutes each.

---

## Q1: Design a serving system for 100K requests/day on a single A100

**My answer (write before reading hints):**



**Hints (read after):**
- 100K req/day = ~1.15 req/sec average, but peak matters more than average
- A100 80GB: estimate weight size (model in fp16) then remaining VRAM for KV cache
- Continuous batching, not static — why?
- TTFT SLA vs throughput SLA are different constraints
- Quantization: does AWQ hurt quality enough to matter for your use case?

---

## Q2: Why is KV cache memory the bottleneck, not compute?

**My answer:**



**Hints:**
- During decode, you generate 1 token at a time — batch size for compute is effectively 1
- But you must read ALL previous K and V tensors from HBM for every decode step
- KV cache size = 2 * num_layers * num_heads * head_dim * seq_len * batch * dtype_bytes
- Memory bandwidth (TB/s) not TFLOP/s limits how fast you can decode

---

## Q3: A model is memory-bound. What are your first 3 interventions?

**My answer:**



**Hints:**
- Quantization: reduce model weight size → fewer bytes to read from HBM
- Operator fusion: reduce number of memory round-trips (write output → read it back → write again)
- Increase arithmetic intensity: larger batch size means more compute per byte loaded

---

## Q4: Walk me through a request hitting vLLM from HTTP to first token

**My answer:**



**Hints (trace the code):**
- FastAPI endpoint → AsyncLLMEngine.add_request()
- Scheduler: selects sequences to run based on KV cache availability
- BlockManager: allocates physical KV cache blocks (PagedAttention)
- Worker: calls model forward pass with paged attention kernel
- Sampler: samples next token from logits
- Streamer: sends token back to client

---

## Q5: Triton vs CUDA C++ — when do you pick each?

**My answer:**



**Hints:**
- Triton: faster iteration, Python-native, auto-tuning, covers 90% of ops
- CUDA: warp-level intrinsics (shuffle, vote), LDGSTS async memory copies, CUTLASS gemm tiles
- Triton compiles to PTX anyway — you give up fine-grained control for productivity
- For a new attention variant: start in Triton, move to CUDA only if you hit a wall

---

## Q6: How does speculative decoding work? What can go wrong?

**My answer:**



**Hints:**
- Draft model generates k tokens in parallel
- Target model verifies all k tokens in one forward pass (parallel, not sequential)
- Acceptance rate α: if tokens are rejected, you fall back to target model output
- Speedup = α * k (roughly) — works best when draft and target agree often
- Failure mode: draft model too different from target → low acceptance rate → overhead with no benefit

---

## Q7: What is tensor parallelism and what communication does it require?

**My answer:**



**Hints:**
- Split weight matrices across GPUs: each GPU holds a shard
- Linear layer: split along output dimension → each GPU computes partial result → AllReduce to sum
- Attention: split heads across GPUs (each GPU processes a subset of heads)
- Communication: NCCL AllReduce after each linear layer — latency sensitive, requires fast interconnect (NVLink)
- Contrast with pipeline parallelism: split layers, not weights — communication is point-to-point but introduces bubbles
