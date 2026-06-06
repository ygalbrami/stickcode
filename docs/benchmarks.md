# Benchmarks

StickCode is measured against two baselines on **streaming text**:

1. **Brotli only** — `zlib` stream compress / decompress
2. **Manual stream** — Brotli stream + AES-256-GCM (typical DIY pipeline)
3. **StickCode stream** — `pipeEncrypt` / `pipeDecrypt`

---

## Methodology

| Parameter | Value |
|-----------|-------|
| Corpus | ~100 KB synthetic JSONL-style text |
| Qualities tested | 6, 7, 8, 9, 10, 11 |
| Warmup runs | 1 |
| Measured runs | 5 (median reported) |
| Platform | macOS, Node.js 18+ |
| Metrics | Output size, compression ratio, pack ms, unpack ms, round-trip |

The benchmark script itself is **not** published in this repository (it lives in the vendor's private engine tree). Results are reproduced from the vendor's internal harness and published here for transparency.

---

## Results summary (100 KB text)

At **quality 6** (recommended default for text):

| Pipeline | Output | Saved | Pack | Unpack |
|----------|--------|-------|------|--------|
| Brotli only | 15.4 KB | 84.6% | 18.6 ms | 2.9 ms |
| Manual stream | 15.5 KB | 84.5% | 7.0 ms | 3.2 ms |
| **StickCode** | 15.5 KB | 84.5% | **5.5 ms** | **2.3 ms** |

StickCode matches manual stream **output size** (same crypto + compression stack) with **lower pack latency** on this corpus at Q6.

At **quality 11** (maximum compression), all three pipelines converge on ~13.1 KB output; pack time dominates (~265–300 ms).

---

## Full report

See [benchmark/benchmark-results.md](../benchmark/benchmark-results.md) for per-quality tables.

---

## What we do not claim

- Binary / video benchmarks (encryption overhead dominates; compression gain is minimal)
- Cross-platform numbers for every OS/arch prebuild
- Comparison to non-Node native tools

Request additional benchmark scenarios via GitHub Issues or vendor support.
