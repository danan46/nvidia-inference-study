# Week 1 — PyTorch Inference Internals

## Checklist

- [ ] Explain the difference between torch.no_grad() and torch.inference_mode()
- [ ] Run torch.compile on a model and measure latency improvement
- [ ] Profile a model with torch.profiler and identify top-3 slow ops
- [ ] Compare FP32 / FP16 / INT8 latency and VRAM on the same model
- [ ] Export a model to ONNX and benchmark with onnxruntime

---

## Exercise 1 — `compile_benchmark.py`

Compare eager vs compiled inference on the same model:

```python
import torch, time, transformers

model_id = "distilbert-base-uncased"
tokenizer = transformers.AutoTokenizer.from_pretrained(model_id)
model = transformers.AutoModel.from_pretrained(model_id).cuda().eval()

inputs = tokenizer("Hello world", return_tensors="pt").to("cuda")

def benchmark(fn, n=50, warmup=5):
    for _ in range(warmup): fn()
    torch.cuda.synchronize()
    start = time.perf_counter()
    for _ in range(n): fn()
    torch.cuda.synchronize()
    return (time.perf_counter() - start) / n * 1000  # ms

# Eager
eager_fn = lambda: model(**inputs)
eager_ms = benchmark(eager_fn)

# Compiled
compiled_model = torch.compile(model)
compiled_fn = lambda: compiled_model(**inputs)
compiled_ms = benchmark(compiled_fn)

print(f"Eager:    {eager_ms:.2f} ms")
print(f"Compiled: {compiled_ms:.2f} ms")
print(f"Speedup:  {eager_ms / compiled_ms:.2f}x")
```

Record results in the table below.

---

## Exercise 2 — `precision_comparison.py`

Load the same model in FP32, FP16, and INT8 (bitsandbytes). For each:
- Measure average latency (50 runs, 5 warmup)
- Measure VRAM: `torch.cuda.max_memory_allocated() / 1e6` MB
- Verify output is still coherent (logits not NaN)

```python
import bitsandbytes  # pip install bitsandbytes
from transformers import AutoModelForCausalLM

# INT8 loading
model_int8 = AutoModelForCausalLM.from_pretrained(model_id, load_in_8bit=True)
```

---

## Exercise 3 — `profiler_trace.py`

```python
import torch
from torch.profiler import profile, record_function, ProfilerActivity

with profile(activities=[ProfilerActivity.CPU, ProfilerActivity.CUDA],
             record_shapes=True) as prof:
    with record_function("model_inference"):
        for _ in range(20):
            with torch.inference_mode():
                model(**inputs)

# Print top ops by CUDA time
print(prof.key_averages().table(sort_by="cuda_time_total", row_limit=10))

# Export Chrome trace (open at chrome://tracing)
prof.export_chrome_trace("trace.json")
```

In `notes/profiler_findings.md`, write down:
- Top 3 ops by CUDA time
- Are they compute-bound or memory-bound?
- What percentage of time is spent in attention vs feed-forward?

---

## Exercise 4 — `onnx_export.py`

Export a model to ONNX and benchmark with onnxruntime-gpu:

```python
import torch, onnxruntime as ort
import numpy as np

# Export
torch.onnx.export(model, (input_ids,), "model.onnx",
                  input_names=["input_ids"],
                  output_names=["logits"],
                  dynamic_axes={"input_ids": {0: "batch", 1: "seq"}})

# Benchmark ORT
sess = ort.InferenceSession("model.onnx", providers=["CUDAExecutionProvider"])
ort_inputs = {"input_ids": input_ids.cpu().numpy()}

# Time it and compare to PyTorch
```

Inspect the graph with Netron: https://netron.app (drag and drop your .onnx file)

---

## Results Log

### Precision comparison (model: ___, GPU: ___)

| Precision | Latency (ms) | VRAM (MB) | Coherent output |
|-----------|-------------|-----------|-----------------|
| FP32 | | | |
| FP16 | | | |
| INT8 (bnb) | | | |

### torch.compile speedup (model: ___, GPU: ___)

| Mode | Latency (ms) | Speedup |
|------|-------------|---------|
| Eager | | 1.0x |
| torch.compile | | |

### torch.profiler top ops

| Op | CUDA Time (ms) | % total |
|----|----------------|---------|
| | | |
| | | |
| | | |
