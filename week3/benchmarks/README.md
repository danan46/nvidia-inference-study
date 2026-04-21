# Week 3 — Benchmark Harness (Portfolio Piece 2)

This becomes a public GitHub repo with reproducible benchmark results.

## What to measure

| Metric | Description |
|--------|-------------|
| TTFT | Time To First Token (ms) — prefill latency |
| TPOT | Time Per Output Token (ms) — decode speed |
| Throughput | Requests/second, tokens/second |
| p50 / p99 latency | Tail latency under concurrent load |
| VRAM peak | GPU memory at max batch |

## Test matrix

- Models: same model on both frameworks
- Concurrency: 1, 4, 8, 16, 32 simultaneous requests
- Input length: 128, 512, 1024, 2048 tokens
- Output length: 64, 256 tokens
- Quantization: fp16 vs AWQ int4

## Reproducibility requirements

- Docker or conda environment exported in the repo
- Script that runs the full benchmark in one command
- Results as CSV + plots
- Hardware info in README (GPU model, VRAM, driver version)
