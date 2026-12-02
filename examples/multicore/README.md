# Multi-core batch examples

Each example encrypts 8 independent messages as one batch, decrypts them again and prints whether the round trip matched.
Worker selection is automatic; each example has one switch to force a single worker.

| File | Platform | Single-worker switch |
|---|---|---|
| [`batch-encrypt.js`](batch-encrypt.js) | Node.js (`npm install stickcode`) | `SINGLE_WORKER=1 node batch-encrypt.js` |
| [`BatchExample.java`](BatchExample.java) | Android (Java) | `BatchExample.run(true)` |
| [`BatchExample.swift`](BatchExample.swift) | iOS (Swift) | `runBatchExample(singleWorker: true)` |
| [`batch.c`](batch.c) | C core | `./batch --single-worker` |

Keys in these files are demo values; use a key from your platform's secure random source or key store in production.
See the main README for what multi-core batching does, measured throughput, trade-offs and how to turn it off.
