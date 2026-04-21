# Paper Notes

---

## PagedAttention (vLLM) — Kwon et al. 2023
**Link:** https://arxiv.org/abs/2309.06180
**Date read:**

**Core problem it solves:**

**Key insight:**

**How KV cache is managed (before vs after):**

**What is a "block" in PagedAttention?**

**Why does fragmentation matter?**

**Questions after reading:**

---

## SGLang / RadixAttention — Zheng et al. 2024
**Link:** https://arxiv.org/abs/2312.07104
**Date read:**

**Core problem it solves:**

**What is a radix tree and why is it used?**

**How does prefix caching work here vs vLLM?**

**What is "structured generation" and how does SGLang accelerate it?**

**When would you choose SGLang over vLLM?**

---

## FlashAttention-2 — Dao et al. 2022
**Link:** https://arxiv.org/abs/2205.14135
**Date read:**

**The IO complexity argument (standard attention):**

**How FlashAttention reduces HBM reads/writes:**

**What is tiling in this context?**

**How does this connect to the Triton tutorials?**

---

## Megatron-LM — Narayanan et al. 2021
**Link:** https://arxiv.org/abs/1909.08053
**Date read:**

**Three types of parallelism covered:**

**Tensor parallelism — how is the attention layer split?**

**Pipeline parallelism — what is a "bubble"?**

**1F1B scheduling — how does it reduce bubble size?**

**What communication happens between GPUs for each strategy?**
