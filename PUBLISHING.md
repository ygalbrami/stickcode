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

## iOS SDK (binary release assets)

The iOS SDK is **not** stored in git (the XCFrameworks are ~8 MB each); it is attached to a GitHub Release. This repository carries
only `ios/*.podspec`, the root `Package.swift` (SwiftPM requires it at the root), `ios/include/` (public `sc.h` + module map),
`ios/PrivacyInfo.xcprivacy`, `ios/SHA256SUMS`, `ios/VERSION` and the docs. **Never** add implementation source, `.swift` sources, `.a/.o`
files, OpenSSL/Brotli source, keys, provisioning profiles, logs or build output (the private validator fails on any of them).

Version stream: `ios/VERSION` (`6.1.0`, tag `v6.1.0`) is independent of `VERSION`/npm (`6.0.19`). A tag containing `-` (e.g. a future
`6.2.0-rc.1`) is created as a GitHub *pre-release* by the workflow; a plain `vX.Y.Z` tag is a normal release and GitHub will show it as
**Latest** (the README badge links to `releases/latest`) — decide whether the iOS SDK should be the "Latest" release or keep the Node release
there (`gh release edit v6.1.0 --latest=false`).

The previous beta (`v6.1.0-beta.1`) stays untouched. The three SwiftPM zips of 6.1.0 are byte-identical to the beta's (same binaries and
Swift module interfaces); only the CocoaPods bundle zip differs (it now also carries the third-party notices and licence texts).

### Stable release gate — owner confirmations (2026-11-30)
1. **SDK licence:** the existing StickCode proprietary licence covers the iOS SDK binaries, and public download without a licence key is intended (the SDK performs no licence check).
2. **Status:** released as stable `6.1.0` with the disclosure in `ios/README.md` ("Limitations"): independent cryptographic review pending; SC2 not fully frozen.
3. **Privacy manifest:** reason `C617.1` kept. Evidence: a linked app imports only `stat`/`fstat`/`lstat` (File-timestamp category); in the pinned OpenSSL source they are in config loading
   (disabled), seed-file, certificate-directory and file-store code (unused by the SDK) and a `/dev/urandom` fallback used only if `getentropy` fails. Not yet validated with Apple's privacy report / TestFlight.
4. The C core is built from the pinned `openssl-3.5.9.tar.gz` (SHA-256 `603f5602e2eef00d77fbd429d34dcd5822bb301757a1bc9cdb24c670f1eb859a`); two builds are bit-identical.

Owner steps after the gate (nothing here has been run for you; the stable assets are prepared on the local branch `release/ios-6.1.0`):
1. Review and merge `release/ios-6.1.0` into `main`; push `main`.
2. Create the assets with the vendor's private release tooling (it rewrites `ios/*.podspec`, `Package.swift`, `ios/SHA256SUMS`); the expected files are:
   `StickCode-ios-6.1.0.zip`, `StickCodeCore.xcframework.zip`, `StickCode.xcframework.zip`, `StickCodeKeychain.xcframework.zip`, `SHA256SUMS`.
3. Tag and push: `git tag -a v6.1.0 -m "StickCode iOS SDK 6.1.0" && git push origin v6.1.0` (the workflow creates the release from `docs/releases/v6.1.0.md`).
4. Upload the five assets: `gh release upload v6.1.0 StickCode-ios-6.1.0.zip StickCodeCore.xcframework.zip StickCode.xcframework.zip StickCodeKeychain.xcframework.zip SHA256SUMS`.
5. Verify from the public URLs: `shasum -a 256 -c SHA256SUMS`; `pod spec lint ios/StickCode.podspec`; a clean SwiftPM project with `exact: "6.1.0"`; the examples in `examples/mobile/`.
6. Only after explicit approval (optional): `pod trunk register <email> "<name>"` once, then `pod trunk push ios/StickCode.podspec`, then
   `pod trunk push ios/StickCodeKeychain.podspec` (it can only be linted after `StickCode` is on Trunk). Names `StickCode`, `StickCodeKeychain` and `StickCodeCore` were free on Trunk when checked.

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
