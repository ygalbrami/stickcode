# StickCode mobile examples

Consumer-facing examples for the **StickCode iOS SDK `6.1.0`** (binary-only). They use only the public
API and the public release assets of tag [`v6.1.0`](https://github.com/ygalbrami/stickcode/releases/tag/v6.1.0);
nothing here contains implementation source, and nothing references a local path.

| Example | What it shows |
|---|---|
| [`ios-swiftpm/`](ios-swiftpm/) | Swift Package Manager: `import StickCode` / `import StickCodeKeychain`, encrypt + decrypt, wrong-key and corruption handling, Keychain key generation |
| [`ios-cocoapods/`](ios-cocoapods/) | CocoaPods `Podfile` (public podspecs of the tag), minimal Swift and Objective-C (`@import StickCodeCore;`) usage |
| [`android/`](android/) | **Placeholder** — no public Android artifact exists yet |

**Version streams (separate):** the iOS SDK is `6.1.0` (see [`../../ios/VERSION`](../../ios/VERSION)); the Node.js package
`stickcode` on npm is `6.0.19` (see [`../../VERSION`](../../VERSION)). The Node examples in the parent folder do not apply to mobile.

> Known limitations: the independent cryptographic review is pending and SC2 is not fully frozen (see [ios/README.md](../../ios/README.md#limitations)).
> Keys in the examples are generated with the system CSPRNG and are never printed or logged.
