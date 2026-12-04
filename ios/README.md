# StickCode for iOS — binary SDK

**Version `6.3.0` · iOS 13.0+ · device `arm64`, simulator `arm64` + `x86_64` · Swift 5.5+ and Objective-C**

> **Release 6.3.0** of the iOS SDK (C ABI version 1). Read [Limitations](#limitations) and [Licensing](#licensing-and-third-party-components)
> before shipping: **the independent cryptographic review is pending, and the SC2 format is not fully frozen.**

This folder is the **public distribution metadata** of the iOS SDK: podspecs, SwiftPM manifest (at the repository root),
public headers, privacy manifest and checksums. The compiled SDK is attached to the GitHub Release
[`v6.3.0`](https://github.com/ygalbrami/stickcode/releases/tag/v6.3.0) (binary-only; the implementation source is
proprietary and is not published). It is independent of the Node.js package `stickcode` on npm.

| Release asset | Used by |
|---|---|
| `StickCode-ios-6.3.0.zip` | CocoaPods (`StickCode`, `StickCodeKeychain`) |
| `StickCodeCore.xcframework.zip`, `StickCode.xcframework.zip`, `StickCodeKeychain.xcframework.zip` | Swift Package Manager |
| `SHA256SUMS` | integrity of every file in the XCFrameworks and of every zip |

## Install

### Swift Package Manager
Xcode → *File ▸ Add Package Dependencies…* → `https://github.com/ygalbrami/stickcode` → *Exact Version* `6.3.0`, or:
```swift
.package(url: "https://github.com/ygalbrami/stickcode", exact: "6.3.0")
// (exact: needs swift-tools-version 5.6+; older tools: .exact("6.3.0"))
// target dependencies:
.product(name: "StickCode", package: "stickcode"),
.product(name: "StickCodeKeychain", package: "stickcode")   // optional Keychain key vault
```

### CocoaPods
CocoaPods Trunk became read-only on 2 December 2026 and accepts no new podspecs (6.1.0 remains there), so point at the podspecs of the tag:
```ruby
platform :ios, '13.0'
target 'MyApp' do
  use_frameworks! :linkage => :static   # plain use_frameworks! and no use_frameworks! also work
  pod 'StickCode',         :podspec => 'https://raw.githubusercontent.com/ygalbrami/stickcode/v6.3.0/ios/StickCode.podspec'
  pod 'StickCodeKeychain', :podspec => 'https://raw.githubusercontent.com/ygalbrami/stickcode/v6.3.0/ios/StickCodeKeychain.podspec'
end
```
Swift Package Manager (above) is the other supported path.

## Use
```swift
import StickCode

let key = try StickKey(key: secret32Bytes, keyId: public16Bytes)          // 32-byte secret, 16-byte public id
let blob = try key.encrypt(plaintext, aad: context, flags: StickCode.flagCompress, quality: 5)   // Brotli quality 0...11
let back = try key.decrypt(blob, aad: context)                              // throws StickCodeError (authFailed, …)
```

For independent messages, use `encryptBatch` for automatic scheduling; results stay in input order. Pass
`StickBatchOptions(singleWorker: true)` to disable parallel work for battery, thermal, debugging, or small-message workloads.
The API never splits one authenticated SC2 message, and each result reports its own status.
```objc
@import StickCodeCore;                    // C ABI: sc_key_new, sc_encrypt, sc_decrypt, sc_free, …
```
Keys: generate them from the platform CSPRNG; `StickCodeKeychain.KeychainKeyVault` creates and stores keys with
`kSecAttrAccessibleWhenUnlockedThisDeviceOnly`, non-synchronizable (needs the app's keychain entitlement).
Wrong keys, wrong AAD, corrupted or truncated blobs are rejected with an error and no output; nothing is logged.

## Examples
Complete, consumer-facing examples (public API only) live in [`examples/mobile/`](../examples/mobile/):
[Swift Package Manager](../examples/mobile/ios-swiftpm/) (encrypt/decrypt, wrong key, corruption, Keychain key generation) and
[CocoaPods](../examples/mobile/ios-cocoapods/) (`Podfile`, Swift, Objective-C). Android: [placeholder](../examples/mobile/android/), no public artifact yet.

## Version streams
This SDK: `6.3.0` (this folder's [`VERSION`](VERSION), tag `v6.3.0`). Node.js package `stickcode` on npm: `6.3.0`
(repository [`VERSION`](../VERSION)). They are released independently.

## Links
Release: https://github.com/ygalbrami/stickcode/releases/tag/v6.3.0 ·
assets: `https://github.com/ygalbrami/stickcode/releases/download/v6.3.0/<asset>` ·
podspecs: `https://raw.githubusercontent.com/ygalbrami/stickcode/v6.3.0/ios/StickCode.podspec` and `…/StickCodeKeychain.podspec`.

## Verify the download
```bash
shasum -a 256 -c SHA256SUMS            # inside the directory holding the assets
swift package compute-checksum StickCodeCore.xcframework.zip     # equals the checksum pinned in Package.swift
```
`Package.swift` pins the SwiftPM checksums and `ios/*.podspec` pin the bundle `sha256`.

## Limitations
- **Independent cryptographic review: pending.** No third-party security review of the core has been performed.
- **SC2 is not fully frozen.** The SC2 container format is specified but not yet frozen (an open item concerns the bound on the compressed size
  checked before authentication). Blobs you store today may need migration if the format changes in a later release; do not assume
  indefinite compatibility until a release states that SC2 is frozen. The public header `sc.h` carries the same status note.
- Platforms: iOS 13+, device `arm64`, simulator `arm64` + `x86_64`. No Mac Catalyst, macOS, tvOS, watchOS or `armv7`; no bitcode.
- A true "before first unlock" Keychain read cannot be tested from an app; the vault uses `kSecAttrAccessibleWhenUnlockedThisDeviceOnly`.
- Android: no public artifact yet (see [examples/mobile/android](../examples/mobile/android/)).

## Release status
| Area | Status |
|---|---|
| SDK build, tests, packaging, distribution (SwiftPM, CocoaPods podspecs, checksums, examples) | **Complete and validated** — device + simulator test matrix, clean consumers, ABI/export check, reproducible build from pinned sources |
| Independent cryptographic review | **Pending — external** (a third party must perform it; it has not been done and nothing here claims it) |
| SC2 format freeze | **Not frozen** — disclosed above; a project decision, not a distribution step |
| Privacy manifest reason `C617.1` | **Owner-approved**; the only remaining check is Apple's own Privacy Report / TestFlight validation of an app that embeds the SDK (needs an Apple Developer account) |
| Apple signing, App Store, TestFlight | **Not required to distribute the SDK**; they apply to the app that integrates it |
| CocoaPods Trunk (`pod 'StickCode', '6.3.0'` without a `:podspec`) | **Not available** — Trunk is read-only since 2 December 2026 (the 6.3.0 podspecs passed a strict lint but cannot be pushed); use the `:podspec` form or SwiftPM |
| Android | No public artifact yet |

## Build provenance
The C core is built from pinned, hash-verified sources: **OpenSSL 3.5.9** (`openssl-3.5.9.tar.gz`, SHA-256
`603f5602e2eef00d77fbd429d34dcd5822bb301757a1bc9cdb24c670f1eb859a`) and **Brotli 1.2.1**, as static libraries with only the 11 `sc_*` functions exported.
Two independent builds from that source produce bit-identical libraries, and the release assets are bit-reproducible (`SHA256SUMS`).

## Privacy manifest
Every framework ships `PrivacyInfo.xcprivacy`: no tracking, no tracking domains, no collected data. The static OpenSSL objects reference
`stat`/`fstat`/`lstat` (file-timestamp APIs), so one required-reason entry is declared (category `NSPrivacyAccessedAPICategoryFileTimestamp`,
reason `C617.1`, files inside the app container; owner-approved). The SDK itself never reads timestamps of any file: OpenSSL configuration loading is disabled,
and the engine, DSO, module and apps components are not built; only AES-256-GCM, HKDF/HMAC and the system RNG are used.

## Licensing and third-party components
The SDK is proprietary; see [LICENSE.md](../LICENSE.md). The binaries statically contain **OpenSSL 3.5.9** (Apache-2.0) and **Brotli 1.2.1** (MIT):
their notices and licence texts are in [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md) and [`licenses/`](licenses/), and are also shipped
inside `StickCode-ios-6.3.0.zip` (the CocoaPods bundle).

## What is (and is not) in this folder
`StickCode.podspec`, `StickCodeKeychain.podspec`, `include/` (public `sc.h` + module map), `licenses/` (third-party licence texts),
`PrivacyInfo.xcprivacy`, `SHA256SUMS`, `VERSION`. No implementation source, no OpenSSL/Brotli source, no keys, profiles, logs or build output.
Third-party components linked into the binary (OpenSSL 3.5.9, Brotli 1.2.1): see [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md).
