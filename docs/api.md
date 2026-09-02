# API Reference

Main module (after `npm install stickcode`):

```javascript
const stickcode = require('stickcode-native');
```

---

## License mode (production)

```javascript
await stickcode.initFromFile(); // auto-finds *.lic in the project folder
// or: await stickcode.initFromFile('/path/to/license.lic');
// or, with parsed license JSON already in hand: await stickcode.init(licenseObject);

stickcode.encrypt(buffer, options?);
stickcode.decrypt(buffer);
stickcode.getMachineId();
stickcode.getLicenseFeatures();
```

After `initFromFile()`/`init()`, do **not** pass a raw AES key to `encrypt` / `decrypt` — and in a published npm build you can't: raw 32-byte keys are rejected outside of development source builds. See [installation.md](installation.md) for `.lic` placement and device activation.

---

## Key mode (development / examples)

Pass a **32-byte** `Buffer` as the second argument:

```javascript
const crypto = require('crypto');
const key = crypto.createHash('sha256').update(passphrase).digest();

stickcode.encrypt(input, key, options?);
stickcode.decrypt(input, key);
```

---

## Buffer API

### `encrypt(input, key, options?)`

Preprocess (optional) → Brotli → AES-256-GCM.

```javascript
const packed = stickcode.encrypt(inputBuffer, key, {
  quality: 6,
  preprocessFlags: 0,
  tokenize: false,
});
```

Returns buffer wire format: `[version:1][iv:12][tag:16][ciphertext...]`  
`version` = `0x05` (encrypted) or `0x00` (compress-only).

### `decrypt(input, key)`

Reverses `encrypt()`.

### `compressOnly(input, options?)`

Brotli only, no AES.

### `encodePipeline(input, options?)` / `decodePipeline(input)`

Lower-level compress / decompress without AES wrapper.

**These three provide no authentication or integrity protection at all** — not just "no encryption." A corrupted or maliciously crafted input can produce incorrect output or a decode error; a successful decode does not mean the input wasn't tampered with. Do not feed untrusted/attacker-controlled data to `decodePipeline()`/`compressOnly` expecting any tamper-detection guarantee — use `encrypt()`/`decrypt()` (or the streaming/`decryptFile()` equivalents) for that.

---

## Streaming API

For large files and binary data:

```javascript
const fs = require('fs');

await stickcode.pipeEncrypt(
  fs.createReadStream('video.mp4'),
  fs.createWriteStream('video.mp4.scnp'),
  key,
  { quality: 6 }
);

await stickcode.pipeDecrypt(
  fs.createReadStream('video.mp4.scnp'),
  fs.createWriteStream('video.mp4'),
  key
);
```

> **Security note:** the AES-GCM tag is only checked once, at the end of the stream. `pipeDecrypt()` accepts an already-created destination stream, so a tampered or corrupted `.scnp` can leave real, correctly-decrypted-but-unauthenticated plaintext at `destination` before the failure is reported. `pipeDecrypt()` itself can't protect against this — it doesn't control when or how the destination file was opened.

### `decryptFile(sourcePath, destPath, key?)`

**Recommended** for file-to-file streaming decryption. Takes plain paths instead of streams: it decrypts into a temporary file in the same directory as `destPath` and only atomically renames it into place once decryption, decompression, and authentication have all fully succeeded. On any failure, `destPath` is left completely untouched — a pre-existing file there survives byte-for-byte.

```javascript
await stickcode.initFromFile();
await stickcode.decryptFile('video.mp4.scnp', 'video.mp4');
```

Low-level:

```javascript
const { input, output } = stickcode.createEncryptStream(key, { quality: 6 });
const { input: decIn, output: decOut } = stickcode.createDecryptStream(key);
```

`createDecryptStream()`'s `output` carries the same not-yet-authenticated-until-the-end caveat as `pipeDecrypt()` — prefer `decryptFile()` when the destination is a real file.

Stream wire format: `[version:1][iv:12][ciphertext...][tag:16]`

---

## Options

| Option | Type | Default | Description |
|--------|------|---------|-------------|
| `quality` | number | `6` | Brotli quality 0–11 |
| `preprocessFlags` | number | `0` | Preprocessing bitmask |
| `tokenize` | boolean | `false` | Tokenizer stage |
| `delimiter` | number | `0` | CSV/TSV delimiter hint |
| `compressOnly` | boolean | `false` | Stream: skip AES |

### Preprocess flags (`FLAGS`)

| Flag | Value | Description |
|------|-------|-------------|
| `FLAGS.CLEAN` | `1` | Normalize whitespace |
| `FLAGS.LOWERCASE` | `2` | Lowercase text |
| `FLAGS.TRANSPOSE` | `4` | Transpose CSV/TSV columns |

Use `preprocessFlags: 0` for binary and already-compressed files.

---

## Limits

StickCode rejects a decompression that would exceed these ceilings with an error, rather than allocating without bound. Legitimate files anywhere near these limits are extremely unlikely; if you hit one unexpectedly, check whether the input was corrupted or tampered with.

| Limit | Value | Applies to |
|---|---|---|
| Decompressed size — buffer API | 256 MiB | `decrypt()`, `decodePipeline()`, `compressOnly` round-trips |
| Decompressed size — streaming API | 8 GiB | `pipeDecrypt()`, `decryptFile()`, `createDecryptStream()` |
| Tokenizer input size (`{ tokenize: true }`) | 256 KiB | `encrypt()`, `compressOnly()`, `encodePipeline()` |

Exceeding the tokenizer limit is not an error — larger inputs are compressed normally, just without the tokenizer dictionary stage.

---

## Output files (.scnp)

Convention: encrypted outputs use `.scnp` extension.  
CLI `dec` auto-detects buffer vs stream layout.

---

## Security notes

- **Algorithm:** AES-256-GCM
- **Key size:** 32 bytes, derived via HKDF-SHA256 from your activated commercial license — not stored or hard-coded in your application code
- **Production:** use license mode (`initFromFile()`/`init()`). Passphrase-derived key mode (`SHA-256(passphrase)`) is for development and evaluation only — **published npm builds reject raw 32-byte keys outright**, so there is no way to use key mode in a licensed production install
- Licensed builds: obfuscated runtime + integrity verification on tamper

See [installation.md](installation.md) for license activation.
