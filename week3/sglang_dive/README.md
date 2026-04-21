# Week 3 — SGLang Deep Dive

## Checklist
- [ ] Explain RadixAttention vs PagedAttention — what is the data structure difference?
- [ ] Run SGLang server and compare throughput to vLLM (same model, same hardware)
- [ ] Test structured generation (JSON output) — understand constrained decoding
- [ ] Understand when to prefer SGLang over vLLM

## Key Concept: RadixAttention
PagedAttention manages KV cache as a pool of equal-size blocks.
RadixAttention organizes the KV cache as a radix tree, enabling efficient
prefix sharing across requests with common prefixes (e.g., system prompts).

## When to use SGLang
- High prefix reuse (same system prompt across many requests)
- Structured output (JSON, function calling)
- Multi-call programs where intermediate state is reused

## Benchmark vs vLLM

| Metric | vLLM | SGLang | Notes |
|--------|------|--------|-------|
| TTFT (ms) | | | |
| Throughput (tok/s) | | | |
| With prefix reuse | N/A | | |
