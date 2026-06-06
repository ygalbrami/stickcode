# API Reference

Main module (after `npm install stickcode`):

```javascript
const stickcode = require('stickcode-native');
```

---

## License mode (production)

```javascript
await stickcode.init(licenseObject);

stickcode.encrypt(buffer, options?);
stickcode.decrypt(buffer);
stickcode.getMachineId();
stickcode.getLicenseFeatures();
```

After `init()`, do **not** pass a raw AES key to `encrypt` / `decrypt`.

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

Low-level:

```javascript
const { input, output } = stickcode.createEncryptStream(key, { quality: 6 });
const { input: decIn, output: decOut } = stickcode.createDecryptStream(key);
```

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

## Output files (.scnp)

Convention: encrypted outputs use `.scnp` extension.  
CLI `dec` auto-detects buffer vs stream layout.

---

## Security notes

- **Algorithm:** AES-256-GCM
- **Key size:** 32 bytes
- Derive keys with SHA-256 from passphrases; use a secrets manager in production
- Licensed builds: obfuscated runtime + integrity verification on tamper

See [installation.md](installation.md) for license activation.
