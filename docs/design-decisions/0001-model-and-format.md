# ADR 0001: Model and quantisation format

Status: accepted, to be revisited after memory measurements (2026-12-24)

## Decision
Qwen3-8B in GGUF format, Q4_K_M quantisation. Context capped at 4,096 tokens.

## Memory budget (estimate)
| Item | Bytes |
|---|---|
| Docker memory | 8,218,316,800 |
| Weights (approx.) | 5,030,000,000 |
| KV cache, 4,096 tokens, 16-bit | 603,979,776 |
| Remaining | 2,584,337,024 |

The remainder is shared by activation buffers, logits, tokenizer,
runtime and OS overhead. These are not yet measured.

## Alternatives
- Q8_0 (about 8.71 GB): does not fit.
- Q4_0 (about 4.79 GB): simpler to implement, generally lower quality.

## Trade-off
Q4_K_M mixes quantisation types, so the loader and kernels are more work.
