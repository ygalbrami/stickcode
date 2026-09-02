# Changelog

All notable product releases of StickCode.  
The engine is distributed on npm as `stickcode`; this file tracks customer-facing changes.

Format based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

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
