## Multi-core batch processing

If you have many separate messages to encrypt (files, records, uploads), StickCode can work on several at once and give the results back in the same order.

- **Automatic.** You do not choose a number of workers. StickCode decides from the number of CPU cores, the size of the work and the memory available. Small batches (under 256 KiB in total) and low-memory devices (under 2 GiB available) stay on one core.
- **Only independent messages run in parallel.** Each message is encrypted on its own and is a normal StickCode message; you decrypt it with the usual `decrypt`.
- **One message is never split.** A single authenticated SC2 message is always processed by exactly one worker, so the format and its security properties are unchanged.
- **Failures stay local.** Each result has its own status; one bad message does not affect the others.

### How much faster is it?

| Message size | Data | 1 worker (MiB/s) | Automatic (MiB/s) | Speed-up | CPU time, 1 worker → automatic |
|---|---|---:|---:|---:|---:|
| 64 KiB | compressible | 41.1 | 32.5 | 0.8× (slower) | 35 → 202 ms |
| 64 KiB | random | 26.1 | 27.9 | 1.1× (no gain) | 56 → 239 ms |
| 256 KiB | compressible | 98.4 | 129.3 | 1.3× | 56 → 219 ms |
| 256 KiB | random | 62.9 | 95.2 | 1.5× | 90 → 318 ms |
| 1 MiB | compressible | 149.2 | 293.6 | 2.0× | 152 → 391 ms |
| 1 MiB | random | 76.2 | 164.9 | 2.2× | 300 → 766 ms |

**How we measured.** Each run encrypts a batch of 24 independent messages with `sc_encrypt_batch` (compression on), 1 warm-up round plus 5 timed rounds, and reports the mean of three separate runs. "Compressible" is repeated text; "random" is incompressible. Every output was decrypted and compared outside the timed section, and all round trips passed. Host: macOS x86_64, 8 logical / 4 physical CPUs, 16 GiB RAM, Release build, OpenSSL 3.5.9, Brotli 1.2.1. Throughput is encryption only. These are relative numbers from one desktop machine, not a guarantee: phones and servers differ, so measure on your own hardware (`core/bench/batch_benchmark.c`, and `node/bench/batch-benchmark.js` for Node). Node, whose scheduler is separate, showed the same direction but noisier results: automatic was 1.2×–2.9× faster than `singleWorker` in two runs, using 1.1–2× the CPU time.

**What it costs.** Using more cores finishes a batch sooner, but it is not free:

- **CPU:** total CPU time rises (about 2–6× in the table above), because several cores are busy at once and each batch has some scheduling overhead.
- **Memory:** peak memory grows with the number of messages in flight. In the benchmark the process peaked at about 165 MiB with automatic mode on 1 MiB messages, versus about 130 MiB with one worker (both include the benchmark's own 24 MiB of input). StickCode also limits in-flight input (8 MiB by default, `maxInFlightBytes`).
- **Heat and battery:** more active cores draw more power and warm a phone faster. We did not measure thermal throttling or battery drain, and no portable API reports them, so StickCode does not guess. Test on your target devices if that matters.
- **Small messages:** with many small messages (64 KiB in the table) the coordination overhead is as large as the work, so automatic mode gives no gain and costs more CPU. For batches of many small messages, force one worker (see below).

**Node.js**

```js
'use strict';

/**
 * Batch encryption — encrypt independent messages concurrently, results in input order.
 *
 * Worker count is chosen automatically from payload size and host resources. The only
 * override is `singleWorker: true` (compatibility, battery, debugging, thermal control).
 * A single authenticated message is never split across workers.
 *
 * Run:
 *   node examples/batch-encrypt.js
 *   SINGLE_WORKER=1 node examples/batch-encrypt.js
 */

const crypto = require('crypto');
const stickcode = require('../stickcode-native.js');

async function main() {
  const key = crypto.createHash('sha256').update(process.env.STICK_KEY || 'change-me-in-production').digest();
  const messages = Array.from({ length: 8 }, (_, i) => Buffer.from(JSON.stringify({ id: i, body: 'x'.repeat(1000) })));

  const results = await stickcode.encryptBatch(messages, {
    key,
    singleWorker: process.env.SINGLE_WORKER === '1',
    maxInFlightBytes: 16 * 1024 * 1024,
  });

  results.forEach((r, i) => {
    if (r.status === 'ok') {
      const same = stickcode.decrypt(r.output, key).equals(messages[i]);
      console.log(`#${i} ok ${messages[i].length} -> ${r.output.length} bytes, round-trip ${same ? 'OK' : 'FAILED'}`);
    } else {
      console.error(`#${i} ${r.status}`, r.error || '');
      process.exitCode = 1;
    }
  });
}

main();
```

### How to turn it off

Pass the single-worker option. That is the only setting; there is no worker count to tune, and no global switch.

| Platform | Turn parallelism off |
|---|---|
| Node.js | `stickcode.encryptBatch(inputs, { key, singleWorker: true })` |
| Android | `new BatchOptions(true, 8L * 1024 * 1024)` |
| iOS | `StickBatchOptions(singleWorker: true)` |
| C core | `opt.flags = SC_BATCH_SINGLE_WORKER;` |

Everything else is unchanged: output is identical in format, results stay in input order, and you can also skip the batch API entirely and call `encrypt` / `sc_encrypt` one message at a time. Use single-worker mode for battery or thermal limits, debugging, many small messages, or when other work needs the cores.
