// swift-tools-version:5.5
// StickCode iOS SDK (binary-only) for Swift Package Manager. Generated with the release assets of tag v6.1.0-beta.1.
// SwiftPM requires this file at the repository root. Add: .package(url: "https://github.com/ygalbrami/stickcode", exact: "6.1.0-beta.1")
import PackageDescription

let release = "v6.1.0-beta.1"
let base = "https://github.com/ygalbrami/stickcode/releases/download/\(release)"

let package = Package(
    name: "StickCode",
    platforms: [.iOS(.v13)],
    products: [
        .library(name: "StickCode", targets: ["StickCode", "StickCodeCore"]),
        .library(name: "StickCodeKeychain", targets: ["StickCodeKeychain", "StickCode", "StickCodeCore"]),
    ],
    targets: [
        .binaryTarget(name: "StickCodeCore", url: "\(base)/StickCodeCore.xcframework.zip", checksum: "24e00793ba52490b0c2517bd1574dcfd96985d7eaa6a5a3c77a94628d511b6bc"),
        .binaryTarget(name: "StickCode", url: "\(base)/StickCode.xcframework.zip", checksum: "555af39ffbc5df83eeac4efdfed6a6eaf3521fc79d4bf5f15316a72fe7ec4619"),
        .binaryTarget(name: "StickCodeKeychain", url: "\(base)/StickCodeKeychain.xcframework.zip", checksum: "66fdcf84f9a418f6a575947ea9b718536be8ac243be3ddfceeaf204033ec23b5"),
    ]
)
