# StickCode Examples

Runnable examples for the **npm package** `stickcode`.  
Engine source is not in this repository.

## Setup

From the repository root:

```bash
npm install
```

Requires Node.js 18+ and a valid **commercial license** for production.  
Examples below use **key mode** for evaluation unless noted.

## Run

```bash
node examples/buffer-text.js
node examples/stream-file.js
node examples/compress-only.js
node examples/custom-key.js
node examples/csv-transpose.js
STICKCODE_LICENSE_FILE=/path/to/license.json node examples/license-init.js
```

Or:

```bash
npm run example:buffer
npm run example:stream
```

## Files

| File | Use case |
|------|----------|
| [buffer-text.js](./buffer-text.js) | Encrypt/decrypt small text in memory |
| [stream-file.js](./stream-file.js) | Stream encrypt/decrypt a file on disk |
| [compress-only.js](./compress-only.js) | Brotli without AES |
| [custom-key.js](./custom-key.js) | Passphrase / `STICK_KEY` env |
| [csv-transpose.js](./csv-transpose.js) | CSV `FLAGS.TRANSPOSE` preprocessing |
| [license-init.js](./license-init.js) | `init(license)` — production path |

Fixture: [fixtures/sample.json](./fixtures/sample.json)

## CLI (no JavaScript)

```bash
npx stick enc examples/fixtures/sample.json
npx stick dec examples/fixtures/sample.json.scnp
```
