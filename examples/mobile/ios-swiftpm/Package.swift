// swift-tools-version:5.6
// (`.package(url:exact:)` needs tools 5.6 / Xcode 13.3+; with older tools write `.package(url: "...", .exact("6.1.0-beta.1"))`.)
// Example consumer of the StickCode iOS SDK (pre-release 6.1.0-beta.1) through Swift Package Manager.
// The SDK is binary-only; SwiftPM downloads the checksummed XCFramework zips attached to the GitHub Release of the tag.
import PackageDescription

let package = Package(
    name: "StickCodeExample",
    platforms: [.iOS(.v13)],
    products: [
        .library(name: "StickCodeExample", targets: ["StickCodeExample"]),
    ],
    dependencies: [
        .package(url: "https://github.com/ygalbrami/stickcode", exact: "6.1.0-beta.1"),
    ],
    targets: [
        .target(
            name: "StickCodeExample",
            dependencies: [
                .product(name: "StickCode", package: "stickcode"),
                .product(name: "StickCodeKeychain", package: "stickcode"),   // optional Keychain key vault
            ]
        ),
    ]
)
