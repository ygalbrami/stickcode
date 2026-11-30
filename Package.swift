// swift-tools-version:5.5
// StickCode iOS SDK (binary-only) for Swift Package Manager. Generated with the release assets of tag v6.1.0.
// SwiftPM requires this file at the repository root. Add: .package(url: "https://github.com/ygalbrami/stickcode", exact: "6.1.0")
import PackageDescription

let release = "v6.1.0"
let base = "https://github.com/ygalbrami/stickcode/releases/download/\(release)"

let package = Package(
    name: "StickCode",
    platforms: [.iOS(.v13)],
    products: [
        .library(name: "StickCode", targets: ["StickCode", "StickCodeCore"]),
        .library(name: "StickCodeKeychain", targets: ["StickCodeKeychain", "StickCode", "StickCodeCore"]),
    ],
    targets: [
        .binaryTarget(name: "StickCodeCore", url: "\(base)/StickCodeCore.xcframework.zip", checksum: "d1204c487839f5ae8e3ed0507bf554d059ee16489b33bf92c113dcee4ec03f28"),
        .binaryTarget(name: "StickCode", url: "\(base)/StickCode.xcframework.zip", checksum: "555af39ffbc5df83eeac4efdfed6a6eaf3521fc79d4bf5f15316a72fe7ec4619"),
        .binaryTarget(name: "StickCodeKeychain", url: "\(base)/StickCodeKeychain.xcframework.zip", checksum: "66fdcf84f9a418f6a575947ea9b718536be8ac243be3ddfceeaf204033ec23b5"),
    ]
)
