# iOS example — CocoaPods

StickCode iOS SDK **`6.1.0-beta.1`** (pre-release) · iOS 13+ · binary-only pods whose podspecs download
`StickCode-ios-6.1.0-beta.1.zip` from the [GitHub Release `v6.1.0-beta.1`](https://github.com/ygalbrami/stickcode/releases/tag/v6.1.0-beta.1)
(sha256 pinned in the podspec).

1. Put the [`Podfile`](Podfile) next to your `.xcodeproj` and rename the target `MyApp` to your target.
2. `pod install`, then open the `.xcworkspace`.
3. Add [`Sources/StickCodeExample.swift`](Sources/StickCodeExample.swift) to the app target for the Swift API
   (`import StickCode`, optionally `import StickCodeKeychain`), and
   [`Sources/StickCodeObjCExample.h/.m`](Sources/StickCodeObjCExample.m) for Objective-C (`@import StickCodeCore;`).
   To call the Objective-C function from Swift, add `#import "StickCodeObjCExample.h"` to the target's bridging header.
4. Call them, e.g.:
```swift
for line in try runStickCodeCocoaPodsExample() { print(line) }   // round trip / wrong key / corrupted
precondition(StickCodeObjCExample() == 0)
```
Works with `use_frameworks! :linkage => :static` (shown), plain `use_frameworks!`, and without `use_frameworks!`.
The optional `StickCodeKeychain` pod needs a signed app with a keychain entitlement.

No source of the SDK is downloaded: the pods contain compiled XCFrameworks (`StickCodeCore`, `StickCode`, `StickCodeKeychain`),
Swift module interfaces, the public `sc.h`, the licence and the privacy manifest.
