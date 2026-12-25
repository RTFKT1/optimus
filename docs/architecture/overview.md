# Architecture overview (planned design)

```mermaid
flowchart TD
    C[Client] --> A[API gateway - Python]
    A --> S[Scheduler - Python]
    S --> T[Tokenizer]
    T --> P[Prefill - C++]
    P <--> K[(KV cache)]
    P --> M[Sampler]
    M --> D{Stop?}
    D -- no --> E[Decode one token - C++]
    E <--> K
    E --> M
    D -- yes --> R[Finish]
    M -. streams tokens .-> A
```

| Component | Responsible for | Not responsible for |
|---|---|---|
| API gateway | Validation, streaming replies | Model maths |
| Scheduler | Order and admission of requests | Model maths |
| Tokenizer | Text to token IDs and back | Generation |
| Engine | Prefill, decode, KV cache, sampling | HTTP, queues |
