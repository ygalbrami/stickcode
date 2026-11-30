# StickCode for iOS — binary SDK (pre-release)

**Version `6.1.0-beta.1` · iOS 13.0+ · device `arm64`, simulator `arm64` + `x86_64` · Swift 5.5+ and Objective-C**

> **Pre-release.** The core has **not** had an independent cryptographic review and its header still says "NOT PRODUCTION".
> Evaluate and integrate internally; do not ship it to end users yet. See [LICENSE.md](../LICENSE.md) for the terms.

This folder is the **public distribution metadata** of the iOS SDK: podspecs, SwiftPM manifest (at the repository root),
public headers, privacy manifest and checksums. The compiled SDK is attached to the GitHub Release
[`v6.1.0-beta.1`](https://github.com/ygalbrami/stickcode/releases/tag/v6.1.0-beta.1) (binary-only; the implementation source is
proprietary and is not published). It is independent of the Node.js package `stickcode` on npm.

| Release asset | Used by |
|---|---|
| `StickCode-ios-6.1.0-beta.1.zip` | CocoaPods (`StickCode`, `StickCodeKeychain`) |
| `StickCodeCore.xcframework.zip`, `StickCode.xcframework.zip`, `StickCodeKeychain.xcframework.zip` | Swift Package Manager |
| `SHA256SUMS` | integrity of every file in the XCFrameworks and of every zip |

## Install

### Swift Package Manager
Xcode → *File ▸ Add Package Dependencies…* → `https://github.com/ygalbrami/stickcode` → *Exact Version* `6.1.0-beta.1`, or:
```swift
.package(url: "https://github.com/ygalbrami/stickcode", exact: "6.1.0-beta.1")
// (exact: needs swift-tools-version 5.6+; older tools: .exact("6.1.0-beta.1"))
// target dependencies:
.product(name: "StickCode", package: "stickcode"),
.product(name: "StickCodeKeychain", package: "stickcode")   // optional Keychain key vault
```

### CocoaPods
Until the pods are on CocoaPods Trunk, point at the podspecs of the tag:
```ruby
platform :ios, '13.0'
target 'MyApp' do
  use_frameworks! :linkage => :static   # plain use_frameworks! and no use_frameworks! also work
  pod 'StickCode',         :podspec => 'https://raw.githubusercontent.com/ygalbrami/stickcode/v6.1.0-beta.1/ios/StickCode.podspec'
  pod 'StickCodeKeychain', :podspec => 'https://raw.githubusercontent.com/ygalbrami/stickcode/v6.1.0-beta.1/ios/StickCodeKeychain.podspec'
end
```
After a Trunk release this becomes `pod 'StickCode', '6.1.0-beta.1'`.

## Use
```swift
import StickCode

let key = try StickKey(key: secret32Bytes, keyId: public16Bytes)          // 32-byte secret, 16-byte public id
let blob = try key.encrypt(plaintext, aad: context, flags: StickCode.flagCompress, quality: 5)   // Brotli quality 0...11
let back = try key.decrypt(blob, aad: context)                              // throws StickCodeError (authFailed, …)
```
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
This SDK: `6.1.0-beta.1` (this folder's [`VERSION`](VERSION), tag `v6.1.0-beta.1`). Node.js package `stickcode` on npm: `6.0.19`
(repository [`VERSION`](../VERSION)). They are released independently.

## Links
Release: https://github.com/ygalbrami/stickcode/releases/tag/v6.1.0-beta.1 ·
assets: `https://github.com/ygalbrami/stickcode/releases/download/v6.1.0-beta.1/<asset>` ·
podspecs: `https://raw.githubusercontent.com/ygalbrami/stickcode/v6.1.0-beta.1/ios/StickCode.podspec` and `…/StickCodeKeychain.podspec`.

## Verify the download
```bash
shasum -a 256 -c SHA256SUMS            # inside the directory holding the assets
swift package compute-checksum StickCodeCore.xcframework.zip     # equals the checksum pinned in Package.swift
```
`Package.swift` pins the SwiftPM checksums and `ios/*.podspec` pin the bundle `sha256`.

## What is (and is not) in this folder
`StickCode.podspec`, `StickCodeKeychain.podspec`, `include/` (public `sc.h` + module map), `PrivacyInfo.xcprivacy`,
`SHA256SUMS`, `VERSION`. No implementation source, no OpenSSL/Brotli source, no keys, profiles, logs or build output.
Third-party components linked into the binary (OpenSSL 3.5.9, Brotli 1.2.1): see [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md).
