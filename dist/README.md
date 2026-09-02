# Obfuscated runtime (`stickcode@6.0.18`)

These are the **exact obfuscated, integrity-signed files** shipped inside `stickcode@6.0.18` on npm — byte-for-byte the same as what `npm install stickcode` downloads. They are published here for transparency: you can inspect precisely what code runs, without the readable engine source (which stays proprietary).

| File | What it is |
|------|-----------|
| [`stick.js`](stick.js) | CLI entry point (`stick enc` / `stick dec`) |
| [`stickcode-native.js`](stickcode-native.js) | Public JS API (`encrypt`, `decrypt`, `pipeEncrypt`, `decryptFile`, …) |
| [`stickcode-stream.js`](stickcode-stream.js) | Streaming encrypt/decrypt implementation |
| [`stickcode-license.js`](stickcode-license.js) | RSA license verification + device activation |
| [`lib/file-integrity.js`](lib/file-integrity.js) | Tamper-detection: hashes and verifies each protected file at load time |

Each file ends in a `//<sha256>` integrity suffix that `lib/file-integrity.js` checks against its own contents at require-time — editing any byte of a protected file causes `process.exit(1)` on load.

## Not runnable standalone

These files depend on other parts of the npm package that are **not** included here by design: the readable loader/utility modules (`lib/load-native.js`, `lib/load-license.js`, `lib/atomic-file.js`, `lib/build-mode.js`, `lib/check-prebuild-install.js`), the compiled native addon (`prebuilds/`), and the C++/compile-fallback sources (`src/`, `c/`, `binding.gyp`). Running `node dist/stick.js` directly from this repo will fail with a missing-module error — that's expected. To actually use StickCode:

```bash
npm install stickcode
```

See the [examples](../examples) for runnable code against the installed package, and [../docs/installation.md](../docs/installation.md) for license setup.

## Verifying this matches npm

```bash
npm pack stickcode@6.0.18
tar -xzf stickcode-6.0.18.tgz
diff package/stick.js dist/stick.js
diff package/stickcode-native.js dist/stickcode-native.js
diff package/stickcode-stream.js dist/stickcode-stream.js
diff package/stickcode-license.js dist/stickcode-license.js
diff package/lib/file-integrity.js dist/lib/file-integrity.js
```

All five should report no differences.
