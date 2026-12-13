# Changelog

All notable product releases of StickCode.
The engine is distributed on npm as `stickcode`; this file tracks customer-facing changes.

Format based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

---

## [6.3.2] — Licensed key derivation: one license file, any of your machines (breaking), 2026-12-13

### Changed
- A licensed install's AES-256 key is now derived only from the customer's license file itself, not from the activating device. **One license file can now be copied to any number of the customer's own machines and all of them will decrypt the same data.** Previously, two machines activated under the same license derived different keys, so a file encrypted on one machine could not be decrypted on another even with the correct license.
- Device activation (and your seat limit) still controls which machines may run the SDK at all — it no longer affects which key results.

### Security
- **Breaking, like the 6.0.5 and 6.3.1 key-derivation changes below.** A `.scnp` file encrypted under 6.3.1 or earlier cannot be decrypted under 6.3.2 without first decrypting it under the version it was encrypted with.
- Customers who need cross-machine decryption of already-encrypted data should contact the vendor before upgrading in place.

## [6.3.1] — Security fix: licensed key derivation hardened against a leftover local cache (breaking), 2026-12-13

### Security
- **Fixed:** in licensed mode, the AES-256 key could, under certain conditions, be reconstructed from a stale local device-activation cache alone, without the license file being present at the time. The key derivation now requires the license file's own cryptographic signature on every use, which is never written to that local cache — so a leftover cache by itself is no longer sufficient to decrypt.
- **Breaking, like 6.0.5:** this changes the derived key relative to 6.3.0. A `.scnp` file encrypted under 6.3.0 or earlier cannot be decrypted under 6.3.1 without first decrypting it under the version it was encrypted with.
- Ciphertext-only security (AES-256-GCM with no key material available to an attacker) was reviewed and remains sound; this fix addresses only the local-cache scenario above.
- We recommend all licensed customers upgrade to 6.3.2 (which also supersedes this key-derivation formula — see above) and re-encrypt any data that must remain accessible across an upgrade. Contact the vendor with questions about a specific deployment.

## [6.3.0] — SC2S streaming API (backward-compatible minor), 2026-12-04

### Added
- **SC2S**: a versioned, chunked, authenticated streaming format for data larger than the 256 MiB one-shot limit, implemented in the C core (`sc_stream_*`), Node (`createSc2sEncryptStream`, `createSc2sDecryptStream`, `pipeSc2sEncrypt`, `pipeSc2sDecrypt`, `pipeDecryptAuto`), Android (Java `StickStream*` and Kotlin wrappers) and iOS (`StickStreamEncryptor`, `StickStreamDecryptor`).
- AES-256-GCM per chunk with a counter nonce, header-bound AAD, key commitment, truncation / reorder / duplicate / splice detection, per-chunk Brotli, cancellation, and decrypt resume at authenticated record boundaries.
- Default chunk size 4 MiB; independent chunks are processed in parallel automatically, `singleWorker` is the only override (no worker-count selector).

### Unchanged
- Existing SC2 messages and the legacy stream keep decrypting; the one-shot `encrypt` limit stays 256 MiB (`ERR_STICKCODE_INPUT_TOO_LARGE`). Public C ABI v1 only gains the `sc_stream_*` functions.

### Release status
- npm `stickcode@6.3.0`, GitHub release `v6.3.0` and Maven Central `io.github.ygalbrami:stickcode-android:6.3.0` are published; CocoaPods Trunk is read-only since 2 December 2026, so iOS installs via SwiftPM or the tag's `:podspec` URL.

### Practical limits (no claim of unlimited size)
- One-shot: 256 MiB. Larger data: SC2S, at most 2^32 chunks per stream, plus storage, filesystem and platform limits.
- Android devices were exercised on arm64-v8a only (other ABIs are build- and symbol-audited). Gradle `connectedDebugAndroidTest` could not install on the test phone (`INSTALL_FAILED_VERIFICATION_FAILURE`, a device package-verifier policy); the same APK installed with `adb install -t` and the instrumentation suite passed there. The Gradle install task is not claimed as passed.

## [6.2.2] — Node patch release, 2026-12-03

- Republishes the validated obfuscated/signed Node runtime with the intended public API, documentation, licenses and darwin-x64/linux-x64 binary artifacts only.
- Retains automatic worker selection for independent-message batches and `{ singleWorker: true }` as the simple opt-out; mobile batch support and benchmark guidance remain documented.

### Release status
- npm `stickcode@6.2.2` is the current package release; mobile artifacts remain separate release candidates.

## [6.2.1] — Independent-message batching, 2026

### Added
- Multi-core batch processing (C core `sc_encrypt_batch`, Node `encryptBatch`, Android `StickKey.encryptBatch`, iOS `StickKey.encryptBatch`) for **independent** messages.
  Workers are chosen automatically from CPU cores, batch size and available memory; small batches (under 256 KiB total) and low-memory devices stay on one core.
  A single authenticated SC2 message is never split; each message is a normal StickCode message. Results keep input order with a per-item status.
- Measured (C core, macOS 8 logical CPUs, 24 messages per batch, mean of 3 runs): automatic vs one worker was 0.8×–1.1× for 64 KiB messages (no gain),
  1.3×–1.5× for 256 KiB and 2.0×–2.2× for 1 MiB; total CPU time rose about 2–6×. Memory use grows with messages in flight (bounded input, 8 MiB by default).
  Thermal and battery effects were not measured. Method and full table: `docs/release-notes-6.2.1.md`.
- **How to turn it off:** Node `{ singleWorker: true }`, Android `new BatchOptions(true, ...)`, iOS `StickBatchOptions(singleWorker: true)`, C `SC_BATCH_SINGLE_WORKER`.
  There is no numeric worker setting and no global switch; single-message calls are unchanged.
- Examples for all four platforms in `stickcode-github/examples/multicore/`; batch benchmarks in `core/bench/batch_benchmark.c` and `node/bench/batch-benchmark.js`.

### Unchanged
- `sc_encrypt` / `sc_decrypt`, SC2 wire format and ABI version. One authenticated message is never split across workers.

### Release status
- npm `stickcode@6.2.1` is published (darwin-x64 prebuild only at the time of the audit). Mobile SDK artifacts carrying the batch API must be rebuilt and published separately.

---

## [6.1.0] — Mobile SDKs, 2026

iOS SDK only; the Node.js package `stickcode` on npm stays at 6.0.19 (separate version stream, see `ios/VERSION`).

### Added
- **iOS SDK 6.1.0** — binary-only Swift Package / CocoaPods distribution (`StickCode`, `StickCodeCore`, `StickCodeKeychain`; iOS 13+, device arm64,
  simulator arm64 + x86_64); see [ios/README.md](ios/README.md). Binaries are GitHub Release assets of tag `v6.1.0` (checksummed in `ios/SHA256SUMS`).
  API/ABI-identical to `6.1.0-beta.1` (same header, exports and Swift interfaces); the C core was rebuilt from the pinned OpenSSL 3.5.9 and Brotli 1.2.1 sources, and the CocoaPods bundle now also ships the third-party notices and licence texts.
- **Android SDK 6.1.0** — verified AAR release asset for `arm64-v8a`, `armeabi-v7a`, `x86_64` and `x86`, with JNI, Java API and 16KB-aligned native segments. Physical-device instrumentation passed 20/20 on the validation device.
  Published to Maven Central as `io.github.ygalbrami:stickcode-android:6.1.0`.
- **Mobile examples** ([examples/mobile/](examples/mobile/)): iOS Swift Package Manager and CocoaPods (Swift + Objective-C), plus Android integration materials.

### Known limitations
- The independent cryptographic review is pending and SC2 is not fully frozen; stored blobs may need migration if the format changes ([ios/README.md#limitations](ios/README.md#limitations)).

---

## [6.1.0-beta.1] — iOS SDK pre-release, 2026

First public iOS pre-release (tag `v6.1.0-beta.1`): binary-only SwiftPM/CocoaPods distribution and examples. Same public API/ABI as 6.1.0.

---

## [6.0.19] — 2026

Maintenance release: device-binding flexibility and documentation accuracy. No breaking changes.

### Added
- `STICKCODE_MACHINE_ID` environment variable — overrides the default `hostname + platform + arch` device identity used for license activation. Useful in environments where the OS hostname isn't stable across restarts (e.g. an unpinned Docker container), where every restart would otherwise look like a new device to the activation server and consume another slot from the license's `maxDevices`.

### Fixed
- Activation's connectivity pre-check now resolves the actual activation server's hostname instead of an unrelated third party, so a network that blocks that third party but can still reach the activation server no longer fails activation with a misleading "no internet" error.
- README's version-compatibility statement now correctly scopes the "existing `.scnp` files decrypt without re-encryption" guarantee to **6.0.5 and later** — licensed-mode key derivation changed at 6.0.5 (see that entry below), so it never applied to 6.0.0–6.0.4.

### Documentation
- Environment variables table now documents `STICKCODE_DEVICE_REGISTRY` (previously undocumented) alongside the new `STICKCODE_MACHINE_ID`.

---

## [6.0.18] — 2026

Security and reliability hardening release. No breaking changes.

### Security
- Capped CSV/TSV transpose-grid reconstruction on decode to a conservative bound derived from the existing decompression size limit, preventing a small malicious/corrupted input from forcing reconstruction of hundreds of millions of auxiliary objects
- Bounded the tokenizer's substitution phase to the same input-size window its pattern-scan phase already used, closing a CPU-cost mismatch (inputs above the threshold compress normally, without tokenization, rather than being rejected)
- Applied write-to-temp-then-rename protection to the CLI's remaining file-writing paths (buffer encrypt, buffer decrypt, stream encrypt) — stream decrypt already had it; an existing destination now survives byte-for-byte on failure across all of them

### Added
- `decryptFile(sourcePath, destPath, options?)` — atomic, path-based file-to-file decryption; recommended over `pipeDecrypt()`/`createDecryptStream()` when writing to a real file destination
- Documented decompression/tokenizer limits (256 MiB buffer API, 8 GiB streaming API, 256 KiB tokenizer input) and that `compressOnly`/`encodePipeline`/`decodePipeline` provide no integrity guarantee

Full notes: [docs/releases/v6.0.18.md](docs/releases/v6.0.18.md). Versions 6.0.6–6.0.17 were incremental npm releases between 6.0.5 below and this consolidation.

---

## [6.0.5] — 2026

### Security
- Removed CLI default passphrase — `--license` or `--key` required
- License AES key via HKDF-SHA256 from activation token (not `SHA256(licenseId + salt)`)
- Removed `STICKCODE_SKIP_INTEGRITY` bypass on published builds
- npm tarball no longer ships C/C++ sources or build tooling

### Changed
- CLI: `--license` flag and `STICKCODE_LICENSE_FILE` for production use
- Smaller published package (prebuilds + runtime JS only)

---

## [6.0.2] — 2026

### Added
- Prebuilt native binaries (`prebuilds/`) — most installs skip `node-gyp`
- Integrity-protected npm distribution
- Improved install reliability across platforms

### Changed
- Native loading via `node-gyp-build` + `lib/load-native.js`
- Proprietary `LICENSE` + `UNLICENSED` on npm

### Security
- Runtime integrity hash on published JS (`//<sha256>` suffix)

---

## [6.0.0] — 2026

### Added
- **Streaming API** — `pipeEncrypt`, `pipeDecrypt`, `createEncryptStream`, `createDecryptStream`
- Automatic CLI mode selection (buffer vs stream by file size/type)
- Stream wire format for `.scnp` outputs from large/binary files

### Changed
- Unified exports from `stickcode-native` module
- Documentation and examples for streaming workflows

---

## [5.0.0] — 2025

### Added
- **AES-256-GCM pipeline** in native C++ (preprocess → Brotli → encrypt)
- Buffer wire format: `[version][iv][tag][ciphertext]`
- `encrypt()` / `decrypt()` on buffers
- CLI `stick enc` / `stick dec`

### Security
- Authenticated encryption (GCM tags)
- Key derivation guidance (SHA-256 of passphrase)

---

## [4.0.0] — 2025

### Added
- Backward compatibility layer for legacy StickCode license JSON format
- RSA license verification + device registry
- `init(license)` — key derived from `licenseId` (no raw key in production apps)

### Changed
- Activation endpoint for first-time device binding

---

## Earlier versions

Internal and legacy releases preceded the public npm package. Contact the vendor for migration notes from pre-4.x deployments.

[6.0.18]: https://github.com/ygalbrami/stickcode/releases/tag/v6.0.18
[6.0.5]: https://github.com/ygalbrami/stickcode/releases/tag/v6.0.5
[6.0.2]: https://github.com/ygalbrami/stickcode/releases/tag/v6.0.2
[6.0.0]: https://github.com/ygalbrami/stickcode/releases/tag/v6.0.0
[5.0.0]: https://github.com/ygalbrami/stickcode/releases/tag/v5.0.0
[4.0.0]: https://github.com/ygalbrami/stickcode/releases/tag/v4.0.0
