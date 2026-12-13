# StickCode

[![Latest release](https://img.shields.io/github/v/release/ygalbrami/stickcode?label=release)](https://github.com/ygalbrami/stickcode/releases/latest)
[![npm](https://img.shields.io/npm/v/stickcode?label=npm)](https://www.npmjs.com/package/stickcode)

**StickCode** is a commercial Node.js compression and encryption engine. It combines Brotli, AES-256-GCM, integrity verification, and streaming into one API — for JSON exports, SQL dumps, logs, backups, and binary assets.

> **Two products, multiple distribution channels.** The **Node.js engine** (`stickcode` on npm), the **iOS SDK** and the **Android SDK** (binary release assets,
> see [ios/README.md](ios/README.md)) are versioned and installed separately; the current SDK release candidate is **6.3.0**.
>
> **This repository is a product showcase.**
> It contains documentation, examples, benchmark reports, release history, and the [obfuscated runtime build](dist/) for transparency.
> **The readable engine source code is proprietary** and is distributed under a [commercial license](LICENSE.md) via npm after purchase — it is not published here in any form.

---

## What you get

| Included here | Distributed via npm (licensed) |
|---------------|--------------------------------|
| Documentation & API reference (Node and iOS) | Prebuilt native addon + compile fallback |
| Runnable examples | RSA license activation & device binding |
| Benchmark reports | The same obfuscated runtime, installable and ready to run |
| [Obfuscated runtime](dist/) — for inspection, not standalone use | Readable engine source (`src/`, `c/`) — proprietary, npm-only |

The [`dist/`](dist/) folder holds the exact obfuscated, integrity-signed JS files shipped in the current npm release — for transparency into what actually runs, without exposing the proprietary source.

---

## Mobile SDKs

### iOS

Binary-only SDK for iOS 13+ (device arm64; simulator arm64/x86_64) via **Swift Package Manager** or **CocoaPods**, with a
Swift API (`import StickCode`), an Objective-C/C module (`@import StickCodeCore;`), an optional Keychain key vault and a privacy
manifest. Installation, checksums and the known limitations are in **[ios/README.md](ios/README.md)**. The binaries are attached to
the GitHub Release `v6.3.0` (not stored in git); the implementation source stays proprietary.

**Android 6.3.0:** the AAR is [`StickCode-6.3.0.aar`](https://github.com/ygalbrami/stickcode/releases/download/v6.3.0/StickCode-6.3.0.aar). Maven Central coordinate: `io.github.ygalbrami:stickcode-android:6.3.0`:

```gradle
repositories { mavenCentral() }
dependencies { implementation("io.github.ygalbrami:stickcode-android:6.3.0") }
```

The artifact contains JNI and the shared SC2 engine for `arm64-v8a`, `armeabi-v7a`, `x86_64` and `x86`; all tested native segments are 16KB-aligned. The Android Java API is under `com.stickcode.core`.

**Mobile examples:** [examples/mobile/](examples/mobile/) — [Swift Package Manager](examples/mobile/ios-swiftpm/), [CocoaPods](examples/mobile/ios-cocoapods/) (Swift + Objective-C) and the Android integration materials.

**Current version:** Node.js package `stickcode` = `6.3.2` ([`VERSION`](VERSION)); mobile SDK = `6.3.0` ([`ios/VERSION`](ios/VERSION)). The Node examples in [examples/](examples/) do not apply to mobile.

---

## Features

- **One-call encrypt / decrypt** for buffers and files
- **AES-256-GCM** authenticated encryption
- **Native C++ pipeline** (Brotli + preprocess + AES) via N-API
- **Streaming** for large and binary files without loading everything into memory
- **Commercial licensing** with RSA signatures and device activation
- **CLI** (`stick enc` / `stick dec`) for files on disk
- **Batch encryption with automatic multi-core scheduling** (C core, Node, Android, iOS): independent messages are processed in parallel, results keep input order, memory is bounded, and the only override is single-worker mode (`singleWorker`); see [node/examples/batch-encrypt.js](../node/examples/batch-encrypt.js)

Text-like formats (JSON, SQL, HTML, CSV, logs) compress strongly before encryption. Already-compressed formats (JPEG, MP4, ZIP, PDF, SQLite) are encrypted with minimal size overhead.

---

## Quick start

Install from npm and place your commercial `*.lic` file in the project folder:

```bash
npm install stickcode
```

```javascript
const stickcode = require('stickcode-native');

await stickcode.initFromFile(); // auto-finds the *.lic in this folder
const packed = stickcode.encrypt(Buffer.from('{"hello":"world"}'), { quality: 6 });
const plain = stickcode.decrypt(packed);
```

No raw key ever appears in application code — the AES key is derived from your activated license. **Published npm builds require a commercial license**: passing a raw 32-byte key to `encrypt()`/`decrypt()` is disabled outside of development source builds.

> **Treat your `.lic` file like a private key.** Since 6.3.2, the AES key is derived only from the
> license file's own content, so anyone with a copy of it (plus a free device-activation seat) can
> decrypt every file ever encrypted under that license, on any machine — not just one compromised
> machine. `chmod 600` the file and `700` its folder, never commit it to git or paste it into a
> ticket/chat unencrypted, and inject it via a secrets manager in CI/containers rather than baking
> it into an image. See [docs/installation.md](docs/installation.md#commercial-license-setup) for
> full placement and permission guidance.

CLI:

```bash
npx stick enc report.json
npx stick dec report.json.scnp
```

See [docs/installation.md](docs/installation.md) and [docs/api.md](docs/api.md).

---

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
 * Needs your commercial license: put one *.lic in the project folder (or set STICKCODE_LICENSE_FILE).
 * Worker count is chosen automatically from payload size and host resources. The only
 * override is `singleWorker: true` (compatibility, battery, debugging, thermal control).
 * A single authenticated message is never split across workers.
 *
 * Run:
 *   node node_modules/stickcode/examples/batch-encrypt.js
 *   SINGLE_WORKER=1 node node_modules/stickcode/examples/batch-encrypt.js
 */

const stickcode = require('stickcode');

async function main() {
  await stickcode.initFromFile(); // finds and verifies your .lic
  const messages = Array.from({ length: 8 }, (_, i) => Buffer.from(JSON.stringify({ id: i, body: 'x'.repeat(1000) })));

  const results = await stickcode.encryptBatch(messages, {
    singleWorker: process.env.SINGLE_WORKER === '1',
    maxInFlightBytes: 16 * 1024 * 1024,
  });

  results.forEach((r, i) => {
    if (r.status === 'ok') {
      const same = stickcode.decrypt(r.output).equals(messages[i]);
      console.log(`#${i} ok ${messages[i].length} -> ${r.output.length} bytes, round-trip ${same ? 'OK' : 'FAILED'}`);
    } else {
      console.error(`#${i} ${r.status}`, r.error || '');
      process.exitCode = 1;
    }
  });
}

main().catch((err) => {
  console.error(err.message || err);
  process.exit(1);
});
```

**Android (Java)**

```java
// StickCode multi-core batch example (Android / Java).
// Encrypts independent messages in parallel; results stay in input order.
// Pass singleWorker = true to turn parallelism off.
import com.stickcode.core.BatchOptions;
import com.stickcode.core.BatchResult;
import com.stickcode.core.StickCode;
import com.stickcode.core.StickCodeException;
import com.stickcode.core.StickKey;
import java.security.SecureRandom;
import java.util.Arrays;
import java.util.List;

public final class BatchExample {
    public static void run(boolean singleWorker) throws StickCodeException {
        byte[] secret = new byte[32], keyId = new byte[16];
        new SecureRandom().nextBytes(secret);
        try (StickKey key = StickKey.create(secret, keyId)) {
            byte[][] messages = new byte[8][1000];
            for (int i = 0; i < messages.length; i++) Arrays.fill(messages[i], (byte) ('a' + i));

            // Automatic worker selection by default; BatchOptions(true, ...) forces one worker.
            BatchOptions options = singleWorker ? new BatchOptions(true, 8L * 1024 * 1024) : new BatchOptions();
            List<BatchResult> results = key.encryptBatch(messages, null, StickCode.FLAG_COMPRESS,
                                                         StickCode.QUALITY_DEFAULT, null, options);
            for (int i = 0; i < results.size(); i++) {
                BatchResult r = results.get(i);
                if (r.status == StickCode.OK) {
                    boolean same = Arrays.equals(key.decrypt(r.output, null), messages[i]);
                    System.out.println("#" + i + " ok " + messages[i].length + " -> " + r.output.length
                            + " bytes, round-trip " + (same ? "OK" : "FAILED"));
                } else {
                    System.out.println("#" + i + " failed: status " + r.status);
                }
            }
        } finally {
            StickCode.wipe(secret);
        }
    }
}
```

**iOS (Swift)**

```swift
// StickCode multi-core batch example (iOS / Swift).
// Encrypts independent messages in parallel; results stay in input order.
// Pass singleWorker: true to turn parallelism off.
import Foundation
import StickCode

func runBatchExample(singleWorker: Bool) async throws {
    var secret = Data((0..<32).map { _ in UInt8.random(in: 0...255) })
    defer { StickCode.wipe(&secret) }
    let key = try StickKey(key: secret, keyId: Data(count: 16))

    let messages = (0..<8).map { Data(repeating: UInt8(ascii: "a") + UInt8($0), count: 1000) }

    // Automatic worker selection by default; singleWorker: true forces one worker.
    let options = StickBatchOptions(singleWorker: singleWorker)
    let results = await key.encryptBatch(messages, flags: StickCode.flagCompress, options: options)

    for (i, r) in results.enumerated() {
        if r.status == 0, let blob = r.output {
            let same = try key.decrypt(blob) == messages[i]
            print("#\(i) ok \(messages[i].count) -> \(blob.count) bytes, round-trip \(same ? "OK" : "FAILED")")
        } else {
            print("#\(i) failed: \(r.error.map { "\($0)" } ?? "status \(r.status)")")
        }
    }
}
```

**C core**

```c
/* StickCode multi-core batch example (C core).
 * Encrypts independent messages in parallel; results stay in input order.
 * Run normally for automatic worker selection, or pass --single-worker to turn parallelism off. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "stickcode/sc.h"

#define COUNT 8
#define MSG_LEN 1000

int main(int argc, char **argv) {
  const int single = argc > 1 && strcmp(argv[1], "--single-worker") == 0;

  uint8_t secret[SC_KEY_LEN], key_id[SC_KEY_ID_LEN] = {0};
  for (size_t i = 0; i < sizeof secret; i++) secret[i] = (uint8_t)(i * 7 + 1); /* demo only: use a CSPRNG key */
  sc_key *key = NULL;
  if (sc_key_new(secret, sizeof secret, key_id, sizeof key_id, &key) != SC_OK) return 1;

  static uint8_t plain[COUNT][MSG_LEN];
  sc_batch_item items[COUNT];
  memset(items, 0, sizeof items);
  for (int i = 0; i < COUNT; i++) {
    memset(plain[i], 'a' + i, MSG_LEN);
    items[i].plaintext = plain[i];
    items[i].plaintext_len = MSG_LEN;
  }

  sc_batch_options opt;
  memset(&opt, 0, sizeof opt);
  opt.struct_size = sizeof opt;
  if (single) opt.flags = SC_BATCH_SINGLE_WORKER; /* the ONLY worker setting that exists */

  int rc = sc_encrypt_batch(key, items, COUNT, SC_FLAG_COMPRESS, SC_QUALITY_DEFAULT, NULL, &opt);
  int bad = rc != SC_OK;
  for (int i = 0; i < COUNT; i++) {
    uint8_t *back = NULL;
    size_t back_len = 0;
    int ok = items[i].status == SC_OK &&
             sc_decrypt(key, items[i].output, items[i].output_len, NULL, 0, NULL, &back, &back_len) == SC_OK &&
             back_len == MSG_LEN && memcmp(back, plain[i], MSG_LEN) == 0;
    printf("#%d %s %d -> %zu bytes, round-trip %s\n", i, single ? "single" : "auto", MSG_LEN,
           items[i].output_len, ok ? "OK" : "FAILED");
    bad |= !ok;
    sc_free(back);
    sc_free(items[i].output);
  }
  sc_wipe(secret, sizeof secret);
  sc_key_free(key);
  return bad ? 1 : 0;
}
```

Runnable copies of these live in [examples/multicore/](examples/multicore/). Run `batch --single-worker` (C) or `SINGLE_WORKER=1 node batch-encrypt.js` (Node) to compare.

### How to turn it off

Pass the single-worker option. That is the only setting; there is no worker count to tune, and no global switch.

| Platform | Turn parallelism off |
|---|---|
| Node.js | `stickcode.encryptBatch(inputs, { singleWorker: true })` |
| Android | `new BatchOptions(true, 8L * 1024 * 1024)` |
| iOS | `StickBatchOptions(singleWorker: true)` |
| C core | `opt.flags = SC_BATCH_SINGLE_WORKER;` |

Everything else is unchanged: output is identical in format, results stay in input order, and you can also skip the batch API entirely and call `encrypt` / `sc_encrypt` one message at a time. Use single-worker mode for battery or thermal limits, debugging, many small messages, or when other work needs the cores.
---

---

## Examples

```bash
npm install
node examples/buffer-text.js
node examples/stream-file.js
```

| Example | Use case |
|---------|----------|
| [buffer-text.js](examples/buffer-text.js) | JSON, SQL, HTML — in-memory buffers |
| [stream-file.js](examples/stream-file.js) | Large / binary files via streams |
| [compress-only.js](examples/compress-only.js) | Brotli without AES |
| [custom-key.js](examples/custom-key.js) | Passphrase / env-based keys |
| [csv-transpose.js](examples/csv-transpose.js) | CSV preprocessing for better compression |
| [license-init.js](examples/license-init.js) | Commercial license + `init()` |

---

## Documentation

| Doc | Description |
|-----|-------------|
| [installation.md](docs/installation.md) | npm install, license setup, CLI |
| [api.md](docs/api.md) | Buffer API, streaming, options |
| [benchmarks.md](docs/benchmarks.md) | Performance methodology & results |

---

## Benchmarks (summary)

Streaming text corpus (~100 KB synthetic JSONL), quality 6, median of runs:

| Pipeline | Output | Saved | Pack time |
|----------|--------|-------|-----------|
| Brotli only | 15.4 KB | 84.6% | 18.6 ms |
| Manual Brotli + AES-GCM stream | 15.5 KB | 84.5% | 7.0 ms |
| **StickCode stream** | 15.5 KB | 84.5% | **5.5 ms** |

Full tables: [benchmark/benchmark-results.md](benchmark/benchmark-results.md).

---

## Requirements

- **Node.js** 18+
- **Commercial license** for production (evaluation examples may use dev keys where documented)

---

## License

StickCode is **proprietary software**. See [LICENSE.md](LICENSE.md).
Third-party components: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

**Purchase & support:** contact the vendor for licensing.
**Issues:** [github.com/ygalbrami/stickcode/issues](https://github.com/ygalbrami/stickcode/issues)

---

## Releases

| Version | GitHub | npm |
|---------|--------|-----|
| **6.3.2** (latest) | [v6.3.2](https://github.com/ygalbrami/stickcode/releases/tag/v6.3.2) | `npm install stickcode@6.3.2` |
| 6.3.1 | not published as a GitHub release | `npm install stickcode@6.3.1` |
| 6.3.0 | [v6.3.0](https://github.com/ygalbrami/stickcode/releases/tag/v6.3.0) | `npm install stickcode@6.3.0` |
| 6.2.2 | not published as a GitHub release | `npm install stickcode@6.2.2` |
| 6.0.19 | [v6.0.19](https://github.com/ygalbrami/stickcode/releases/tag/v6.0.19) | `npm install stickcode@6.0.19` |
| 6.0.18 | [v6.0.18](https://github.com/ygalbrami/stickcode/releases/tag/v6.0.18) | `npm install stickcode@6.0.18` |
| 6.0.5 | [v6.0.5](https://github.com/ygalbrami/stickcode/releases/tag/v6.0.5) | `npm install stickcode@6.0.5` |
| 6.0.2 | [v6.0.2](https://github.com/ygalbrami/stickcode/releases/tag/v6.0.2) | `npm install stickcode@6.0.2` |

The iOS SDK is released separately (tag `v6.1.0`, [ios/README.md](ios/README.md)); it is not an npm release.

GitHub **Releases** track documentation and milestone versions. The runtime engine is distributed on **npm** under a commercial license.

Full history: [CHANGELOG.md](CHANGELOG.md) · [all releases](https://github.com/ygalbrami/stickcode/releases)

---

## Changelog

See [CHANGELOG.md](CHANGELOG.md).
