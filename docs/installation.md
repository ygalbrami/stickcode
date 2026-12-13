# Installation

StickCode is distributed as the npm package **`stickcode`**.  
Engine source code is **not** in this GitHub repository.

---

## Requirements

| Requirement | Notes |
|-------------|-------|
| Node.js | 18 or newer |
| Commercial license | Required for production |
| Compiler | Usually **not** needed on **macOS x64** (prebuild bundled). **Linux** and other platforms compile from source unless a matching prebuild exists |
| Linux build deps | `build-essential`, `libssl-dev` (Debian/Ubuntu) when compiling from source |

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

The vendor delivers a **`*.lic`** file (JSON with RSA `payload` + `signature`), e.g. `LIC-2026-HDKLS_FreeNbuy.lic`.

### Where to place the license

StickCode auto-finds **any `.lic`** file in:

| Priority | Folder |
|----------|----------|
| 1 | `STICKCODE_LICENSE_FILE` or `--license <path>` |
| 2 | `./` (cwd) |
| 3 | `~/.config/stickcode/` |
| 4 | `~/.stickcode/` |
| 5 | `/etc/stickcode/` |

If **multiple** `.lic` files exist, use `--license` or name one `license.lic`.

```bash
sudo mkdir -p /etc/stickcode
sudo cp LIC-2026-HDKLS_FreeNbuy.lic /etc/stickcode/
```

Add `*.lic` to `.gitignore` in project directories.

### Treat the `.lic` file like a private key

Since **6.3.2**, the licensed AES-256 key is derived only from the `.lic` file's own content —
not from `machineId` or anything device-specific. Anyone who obtains a copy of your `.lic` file,
and can also complete device activation against the real server (a free seat under your
`maxDevices` limit), can decrypt **every** `.scnp` file ever encrypted under that license on
**any** machine, not just one compromised machine. Recommendations:

- `chmod 600` the `.lic` file itself and `chmod 700` its containing folder, whichever of the
  search paths above you use.
- Never commit it to git (even a private repo), or paste it unencrypted into a ticket, email or
  chat message — send it through a secrets manager or an already-encrypted channel.
- In CI/CD and containers, mount it from a secrets store at deploy/runtime via
  `STICKCODE_LICENSE_FILE` rather than `COPY`-ing or baking it into an image layer or build
  artifact.
- If a `.lic` file is ever exposed, treat it like a leaked private key: contact the vendor to
  revoke/deactivate the affected devices and reissue a new license, then re-encrypt any data that
  must stay confidential under the new one.

### Application code

```javascript
const stickcode = require('stickcode-native');

await stickcode.initFromFile(); // single *.lic auto-detected
```

3. Encrypt / decrypt **without** passing a raw key:

```javascript
const packed = stickcode.encrypt(data, { quality: 6 });
const plain = stickcode.decrypt(packed);
```

### Environment variables

| Variable | Purpose |
|----------|---------|
| `STICKCODE_LICENSE_FILE` | Path to `license.lic` (overrides auto-search) |
| `STICK_KEY` | Passphrase for dev / key-based mode (not for licensed production) |

### CLI with license

```bash
# license.lic in cwd or /etc/stickcode/ — auto-detected:
npx stick enc data.json

# Explicit path:
npx stick enc data.json --license /etc/stickcode/license.lic
```

Activation state is stored in `node_modules/stickcode/.device_registry` after the first successful run (not in `license.lic`). There is no project-level `node/` folder — only `node_modules/stickcode/`. Use `ls -la node_modules/stickcode/` to see the hidden file.

### Device limit exceeded

This error comes from the **activation server**: another machine is still registered for your `licenseId`. Remove it in the StickCode License Dashboard (License → Remove device), then run stickcode again **with internet**. A missing `.device_registry` on a new install is normal — you still need a free server slot.

```bash
# Optional: clear local cache if this machine had activated before
rm -f node_modules/stickcode/.device_registry
npx stick enc data.json --license ./your-license.lic
```

**Security (6.0.5+):** the CLI has **no default encryption key**. Use `--license` / `STICKCODE_LICENSE_FILE` in production, or `--key` for development only. See [CHANGELOG.md](../CHANGELOG.md) for the 6.3.1 (security fix) and 6.3.2 (machine-independent key) breaking changes to licensed-mode key derivation.

See [examples/license-init.js](../examples/license-init.js).

---

## Updating StickCode

After a new npm release, customers update with standard npm commands.

### package.json (recommended)

```json
{
  "dependencies": {
    "stickcode": "^6.0.14"
  }
}
```

Use **`^`** so `npm update stickcode` installs compatible 6.x releases without editing `package.json`.

### Commands

```bash
npm update stickcode    # update StickCode only
npm update              # update all dependencies
npm list stickcode      # verify installed version
```

### Do not pin exact versions

| Dependency | `npm update` works? |
|------------|---------------------|
| `"stickcode": "^6.0.14"` | Yes |
| `"stickcode": "6.0.14"` | No — locked until you change package.json |

License (`.lic`) and device registry are unaffected by ordinary updates. **Existing `.scnp` archives are the exception that matters:** they remain decryptable across updates *except* at the breaking key-derivation changes 6.0.5, 6.3.1, and 6.3.2 — a file encrypted under an older formula needs that same older version to decrypt it, before you can re-encrypt it under the new one. See [CHANGELOG.md](../CHANGELOG.md).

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
| Native module not found | Ensure Node 18+; on **Linux** run `sudo apt install build-essential libssl-dev` then reinstall |
| Compile errors (`std::string`, OpenSSL path) | Upgrade to **stickcode@6.0.3+**; install `libssl-dev` |
| CLI asks for license or key | **6.0.5+** — pass `--license`, set `STICKCODE_LICENSE_FILE`, or use `--key` |
| License / activation error | Verify license file signature and network access for first activation |
| `process.exit(1)` after editing installed files | Published JS is integrity-signed — reinstall from npm |

For support, open a GitHub Issue or contact the vendor.
