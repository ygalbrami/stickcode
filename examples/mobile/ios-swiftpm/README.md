# iOS example — Swift Package Manager

StickCode iOS SDK **`6.1.0-beta.1`** (pre-release) · iOS 13+ · Swift 5.5+ · binary-only SDK from the
[GitHub Release `v6.1.0-beta.1`](https://github.com/ygalbrami/stickcode/releases/tag/v6.1.0-beta.1).

## Add the SDK to your own app
Xcode → *File ▸ Add Package Dependencies…* → `https://github.com/ygalbrami/stickcode` → **Exact Version** `6.1.0-beta.1`
→ add the products **StickCode** (and optionally **StickCodeKeychain**) to your app target. Or in a `Package.swift`:
```swift
.package(url: "https://github.com/ygalbrami/stickcode", exact: "6.1.0-beta.1")
```
Use *Exact* (a pre-release version is not matched by ranges such as `from:`). The `exact:` label needs `// swift-tools-version:5.6`
(Xcode 13.3+); with older tools write `.package(url: "https://github.com/ygalbrami/stickcode", .exact("6.1.0-beta.1"))`.

## Run the example
[`Sources/StickCodeExample/StickCodeExample.swift`](Sources/StickCodeExample/StickCodeExample.swift) exposes
`runStickCodeExample() throws -> [String]`. Copy the file into an app target (or depend on this package) and call it, e.g. from
`application(_:didFinishLaunchingWithOptions:)`:
```swift
import StickCodeExample
do { for line in try runStickCodeExample() { print(line) } } catch { print("StickCode example failed: \(error)") }
```
It demonstrates: key creation with the system CSPRNG, `encrypt`/`decrypt` with AAD and Brotli (`flagCompress`, quality 0–11),
reading the public key id with `peekKeyId`, **wrong-key** (`StickCodeError.authFailed`), **corrupted/truncated** blobs, and
**Keychain key generation** with `StickCodeKeychain.KeychainKeyVault` (`createKey` → `withKey` → `delete`).

Expected output (no key, key id or plaintext is ever printed):
```
core: ABI 1, <build string>
round trip: OK
key id readable: true
wrong key: rejected (authFailed)
corrupted: rejected (-10)
truncated: rejected (-2)
keychain-generated key round trip: OK
keychain key deleted: true
```
The Keychain part needs a **signed app** with a keychain entitlement; in an unsigned Simulator build the vault throws
(`errSecMissingEntitlement`, -34018) — the crypto part still works.

## Verify what you downloaded
```bash
curl -LO https://github.com/ygalbrami/stickcode/releases/download/v6.1.0-beta.1/SHA256SUMS
curl -LO https://github.com/ygalbrami/stickcode/releases/download/v6.1.0-beta.1/StickCode.xcframework.zip
shasum -a 256 -c SHA256SUMS --ignore-missing
```
