# Installation

StickCode is distributed as the npm package **`stickcode`**.  
Engine source code is **not** in this GitHub repository.

---

## Requirements

| Requirement | Notes |
|-------------|-------|
| Node.js | 18 or newer |
| Commercial license | Required for production |
| Compiler | Usually **not** needed — prebuilt binaries ship in `prebuilds/` |

---

## Install from npm

```bash
npm install stickcode
```

`npm install` runs `node-gyp-build`: loads a matching prebuild when available, otherwise compiles from source (requires C++ toolchain and OpenSSL).

Verify:

```bash
npx stick --help
```

---

## Commercial license setup

1. Obtain a signed license JSON from the vendor.
2. Initialize once in your application:

```javascript
const fs = require('fs');
const stickcode = require('stickcode-native');

const license = JSON.parse(fs.readFileSync('./license.json', 'utf8'));
await stickcode.init(license);
```

3. Encrypt / decrypt **without** passing a raw key:

```javascript
const packed = stickcode.encrypt(data, { quality: 6 });
const plain = stickcode.decrypt(packed);
```

### Environment variables

| Variable | Purpose |
|----------|---------|
| `STICKCODE_LICENSE_FILE` | Path to license JSON (CLI) |
| `STICK_KEY` | Passphrase for dev / key-based mode (not for licensed production) |

### CLI with license

```bash
export STICKCODE_LICENSE_FILE=/path/to/license.json
npx stick enc data.json
npx stick dec data.json.scnp
```

See [examples/license-init.js](../examples/license-init.js).

---

## Command-line interface

Binary name: **`stick`**

| Command | Description |
|---------|-------------|
| `stick enc <file> [quality]` | Encrypt + compress |
| `stick dec <file.scnp> [output]` | Decrypt + decompress |
| `stick help` | Usage |

Common options:

| Option | Description |
|--------|-------------|
| `-o, --output <path>` | Output file |
| `--quality <0-11>` | Brotli quality (default `6`) |
| `--key <passphrase>` | Derive AES key via SHA-256 (dev / non-license mode) |
| `--stream` / `--buffer` | Force streaming or in-memory mode |

---

## Evaluation (this repository)

Clone this showcase repo and install the npm package locally:

```bash
git clone https://github.com/ygalbrami/stickcode.git
cd stickcode
npm install
node examples/buffer-text.js
```

Examples use `require('stickcode-native')` from the installed package.

---

## Troubleshooting

| Issue | Action |
|-------|--------|
| Native module not found | Ensure Node 18+; check OS/arch prebuild availability |
| License / activation error | Verify license file signature and network access for first activation |
| `process.exit(1)` after editing installed files | Published JS is integrity-signed — reinstall from npm |

For support, open a GitHub Issue or contact the vendor.
