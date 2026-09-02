# Publishing to GitHub

This folder (`stickcode-github/`) contains **only** what should be public on GitHub.  
It does **not** include readable engine source: no `src/`, `c/`, `binding.gyp`, native binaries, readable `lib/*.js` loader utilities, or obfuscation scripts. It **does** include `dist/` — the exact obfuscated, integrity-signed JS files from the published npm build, kept in sync with the current release for transparency into what actually ships.

Repository: **https://github.com/ygalbrami/stickcode**

---

## Contents

```
stickcode-github/
├── README.md
├── CHANGELOG.md
├── LICENSE.md
├── VERSION                 ← current GitHub release
├── docs/releases/vX.Y.Z.md ← GitHub Release notes
├── .github/workflows/release.yml
├── dist/                   ← obfuscated runtime, byte-identical to the current npm release
├── examples/
└── benchmark/
```

---

## First-time push

```bash
cd stickcode-github
git init
git add .
git commit -m "StickCode public showcase: docs, examples, benchmarks"
git remote add origin git@github.com:ygalbrami/stickcode.git
git branch -M main
git push -u origin main
```

Create an **empty** repository on GitHub named `stickcode` (no auto-generated README).

---

## Create the GitHub Release (v6.0.2)

After the first push, tag the current version. GitHub Actions will publish the release automatically:

```bash
git tag -a v6.0.2 -m "StickCode 6.0.2"
git push origin v6.0.2
```

Users will see: **https://github.com/ygalbrami/stickcode/releases/tag/v6.0.2**

Release notes are taken from [docs/releases/v6.0.2.md](docs/releases/v6.0.2.md).

### Manual release (alternative)

1. GitHub → **Releases** → **Draft a new release**
2. Tag: `v6.0.2`
3. Title: `StickCode v6.0.2`
4. Paste contents of `docs/releases/v6.0.2.md`
5. Publish

---

## Verify before push

```bash
npm install
node examples/buffer-text.js
```

Ensure no sensitive files:

```bash
find . -name "*.node" ! -path "./node_modules/*"
grep -r "prepare-publish\|integrity-sign" . --include="*.md" --include="*.js" || true
```

---

## Do not upload to the public repo

| Exclude | Reason |
|---------|--------|
| `node/src/`, `node/c/`, `node/binding.gyp`, `node/tools/` | Readable engine / compile-fallback source |
| `node/publish/lib/load-native.js`, `load-license.js`, `atomic-file.js`, `build-mode.js`, `check-prebuild-install.js` | Readable (unobfuscated by design) loader utilities |
| `node/prebuilds/*.node` | Native binaries (ship via npm) |
| Private RSA keys | Security |

Only the five obfuscated, integrity-signed files (`stick.js`, `stickcode-native.js`, `stickcode-stream.js`, `stickcode-license.js`, `lib/file-integrity.js`) go into `dist/` — see below.

Installing `stickcode` from npm in this repo for examples is expected.

---

## Updating `dist/` (obfuscated runtime)

After every npm publish, sync `dist/` to the newly published version so it never drifts from what customers actually install:

```bash
cd stickcode-github
rm -rf /tmp/stickcode-dist-check && mkdir /tmp/stickcode-dist-check && cd /tmp/stickcode-dist-check
npm pack stickcode@<new-version>
tar -xzf stickcode-<new-version>.tgz
cd -

cp /tmp/stickcode-dist-check/package/stick.js dist/stick.js
cp /tmp/stickcode-dist-check/package/stickcode-license.js dist/stickcode-license.js
cp /tmp/stickcode-dist-check/package/stickcode-native.js dist/stickcode-native.js
cp /tmp/stickcode-dist-check/package/stickcode-stream.js dist/stickcode-stream.js
cp /tmp/stickcode-dist-check/package/lib/file-integrity.js dist/lib/file-integrity.js
```

Update the version number in `dist/README.md`, then commit and push. Do **not** copy anything else out of the tarball (no `src/`, `c/`, `binding.gyp`, `prebuilds/`, or the readable `lib/*.js` loader files) — `dist/` holds only the five obfuscated, integrity-signed files.

---

## Future releases

1. Update `VERSION`
2. Add `docs/releases/vX.Y.Z.md`
3. Update `CHANGELOG.md` and `package.json` (`stickcode` dependency version)
4. Sync `dist/` (see above)
5. Commit, push, then:

```bash
git tag -a vX.Y.Z -m "StickCode X.Y.Z"
git push origin vX.Y.Z
```

Optional screenshots: add PNG/WebP files under `docs/screenshots/` and link them from `README.md`.
