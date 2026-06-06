# StickCode Benchmark Report — Streaming Text

**Report date:** June 2026  
**Corpus:** 100 KB synthetic text (JSONL-style paragraphs)  
**Runs:** 5 per quality (median), 1 warmup  
**Compared pipelines:** Brotli-only stream · Manual Brotli+AES-GCM stream · StickCode `pipeEncrypt`/`pipeDecrypt`

---

## Per-quality results

| Q | Pipeline | Output | Saved | Pack | Unpack | OK |
|---|----------|--------|-------|------|--------|-----|
| 6 | Brotli only | 15.4 KB | 84.6% | 18.6 ms | 2.9 ms | yes |
| 6 | Manual stream | 15.5 KB | 84.5% | 7.0 ms | 3.2 ms | yes |
| 6 | **StickCode** | 15.5 KB | 84.5% | **5.5 ms** | **2.3 ms** | yes |
| 7 | Brotli only | 14.6 KB | 85.4% | 7.0 ms | 1.7 ms | yes |
| 7 | Manual stream | 14.6 KB | 85.4% | 7.5 ms | 3.0 ms | yes |
| 7 | StickCode | 14.6 KB | 85.4% | 8.6 ms | 1.8 ms | yes |
| 8 | Brotli only | 14.4 KB | 85.6% | 10.7 ms | 1.9 ms | yes |
| 8 | Manual stream | 14.4 KB | 85.6% | 8.9 ms | 2.6 ms | yes |
| 8 | StickCode | 14.4 KB | 85.6% | 8.9 ms | 2.0 ms | yes |
| 9 | Brotli only | 14.2 KB | 85.8% | 13.3 ms | 2.0 ms | yes |
| 9 | Manual stream | 14.3 KB | 85.7% | 12.6 ms | 1.9 ms | yes |
| 9 | StickCode | 14.3 KB | 85.7% | 12.0 ms | 1.8 ms | yes |
| 10 | Brotli only | 13.7 KB | 86.3% | 96.4 ms | 1.7 ms | yes |
| 10 | Manual stream | 13.8 KB | 86.2% | 78.5 ms | 3.1 ms | yes |
| 10 | StickCode | 13.8 KB | 86.2% | 81.1 ms | 2.2 ms | yes |
| 11 | Brotli only | 13.1 KB | 86.9% | 265.3 ms | 2.3 ms | yes |
| 11 | Manual stream | 13.1 KB | 86.9% | 265.6 ms | 5.5 ms | yes |
| 11 | StickCode | 13.1 KB | 86.9% | 300.8 ms | 5.1 ms | yes |

---

## Median pack time by quality

| Q | Brotli only | Manual stream | StickCode |
|---|-------------|---------------|-----------|
| 6 | 18.6 ms | 7.0 ms | **5.5 ms** |
| 7 | 7.0 ms | 7.5 ms | 8.6 ms |
| 8 | 10.7 ms | 8.9 ms | 8.9 ms |
| 9 | 13.3 ms | 12.6 ms | 12.0 ms |
| 10 | 96.4 ms | 78.5 ms | 81.1 ms |
| 11 | 265.3 ms | 265.6 ms | 300.8 ms |

---

## Takeaways

1. **Compression ratio** is equivalent between Manual stream and StickCode — same Brotli + AES-GCM semantics.
2. At **quality 6**, StickCode stream packing is fastest in this test (native pipeline vs pure-JS DIY wiring).
3. At **quality 11**, CPU cost is dominated by Brotli; pipeline choice matters less than quality setting.
4. For **binary / video**, use streaming for memory bounds; expect ~original size + small header overhead.

---

## Reproducing

Customers with a licensed npm install can request the vendor's internal benchmark script for private reproduction. This public report is updated when major versions ship.
