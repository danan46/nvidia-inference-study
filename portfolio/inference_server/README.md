# Portfolio Piece 1 — FastAPI Inference Server

**Status:** ⬜ Not started

## What this demonstrates
- Production-grade PyTorch inference (FP16, torch.compile, streaming)
- Performance benchmarking methodology
- API design for ML serving

## Planned features
- FastAPI endpoint with async request handling
- FP16 inference with torch.compile
- Server-sent events for streaming token output
- Prometheus metrics (latency, throughput, VRAM)
- Load test with locust — documented results

## Benchmark targets
- Latency < 100ms for single request (small model)
- Throughput: document tokens/sec at batch 1, 4, 8

## Build plan (Week 1 weekend)
- [ ] Basic FastAPI + model loading
- [ ] FP16 + torch.compile
- [ ] Streaming output
- [ ] Benchmark script
- [ ] README with results table
