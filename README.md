# StickCode

[![Latest release](https://img.shields.io/github/v/release/ygalbrami/stickcode?label=release)](https://github.com/ygalbrami/stickcode/releases/latest)
[![npm](https://img.shields.io/npm/v/stickcode?label=npm)](https://www.npmjs.com/package/stickcode)

**StickCode** is a commercial Node.js compression and encryption engine. It combines Brotli, AES-256-GCM, integrity verification, and streaming into one API — for JSON exports, SQL dumps, logs, backups, and binary assets.

> **Two products, multiple distribution channels.** The **Node.js engine** (`stickcode` on npm), the **iOS SDK** and the **Android SDK** (binary release assets,
> see [ios/README.md](ios/README.md)) are versioned and installed separately; the iOS SDK is a **stable release (6.1.0)**.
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
the GitHub Release `v6.1.0` (not stored in git); the implementation source stays proprietary.

**Android 6.1.0:** the verified release AAR is available as [`StickCode-6.1.0.aar`](https://github.com/ygalbrami/stickcode/releases/download/v6.1.0/StickCode-6.1.0.aar). It is also published to Maven Central as `io.github.ygalbrami:stickcode-android:6.1.0`:

```gradle
repositories { mavenCentral() }
dependencies { implementation("io.github.ygalbrami:stickcode-android:6.1.0") }
```

The artifact contains JNI and the shared SC2 engine for `arm64-v8a`, `armeabi-v7a`, `x86_64` and `x86`; all tested native segments are 16KB-aligned. The Android Java API is under `com.stickcode.core`.

**Mobile examples:** [examples/mobile/](examples/mobile/) — [Swift Package Manager](examples/mobile/ios-swiftpm/), [CocoaPods](examples/mobile/ios-cocoapods/) (Swift + Objective-C) and the Android integration materials.

**Two separate version streams:** Node.js package `stickcode` on npm = `6.0.19` ([`VERSION`](VERSION)); iOS SDK = `6.1.0` ([`ios/VERSION`](ios/VERSION), tag `v6.1.0`). The Node examples in [examples/](examples/) do not apply to mobile.

---

## Features

- **One-call encrypt / decrypt** for buffers and files
- **AES-256-GCM** authenticated encryption
- **Native C++ pipeline** (Brotli + preprocess + AES) via N-API
- **Streaming** for large and binary files without loading everything into memory
- **Commercial licensing** with RSA signatures and device activation
- **CLI** (`stick enc` / `stick dec`) for files on disk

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

CLI:

```bash
npx stick enc report.json
npx stick dec report.json.scnp
```

See [docs/installation.md](docs/installation.md) and [docs/api.md](docs/api.md).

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
| **6.0.19** (latest) | [v6.0.19](https://github.com/ygalbrami/stickcode/releases/tag/v6.0.19) | `npm install stickcode@6.0.19` |
| 6.0.18 | [v6.0.18](https://github.com/ygalbrami/stickcode/releases/tag/v6.0.18) | `npm install stickcode@6.0.18` |
| 6.0.5 | [v6.0.5](https://github.com/ygalbrami/stickcode/releases/tag/v6.0.5) | `npm install stickcode@6.0.5` |
| 6.0.2 | [v6.0.2](https://github.com/ygalbrami/stickcode/releases/tag/v6.0.2) | `npm install stickcode@6.0.2` |

The iOS SDK is released separately (tag `v6.1.0`, [ios/README.md](ios/README.md)); it is not an npm release.

GitHub **Releases** track documentation and milestone versions. The runtime engine is distributed on **npm** under a commercial license.

Full history: [CHANGELOG.md](CHANGELOG.md) · [all releases](https://github.com/ygalbrami/stickcode/releases)

---

## Changelog

See [CHANGELOG.md](CHANGELOG.md).
