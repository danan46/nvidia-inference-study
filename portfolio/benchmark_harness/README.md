# Portfolio Piece 2 — vLLM vs SGLang Benchmark Harness

**Status:** ⬜ Not started (Week 3 target)

## What this demonstrates
- Deep familiarity with both frameworks
- Rigorous benchmarking methodology
- Ability to produce reproducible results

## Methodology
- Same model, same hardware, same prompts for both frameworks
- Metrics: TTFT, TPOT, throughput, p99 latency
- Multiple concurrency levels and sequence lengths
- Quantization variants (fp16 vs AWQ)

## Deliverables
- benchmark.py: single script to run full comparison
- results/: CSV files + matplotlib plots
- README with hardware spec + analysis of results
- Observation: where does each framework win and why?
