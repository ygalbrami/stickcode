// swift-tools-version:5.5
// StickCode iOS SDK (binary-only) for Swift Package Manager. Generated with the release assets of tag v6.2.1.
// SwiftPM requires this file at the repository root. Add: .package(url: "https://github.com/ygalbrami/stickcode", exact: "6.2.1")
import PackageDescription

let release = "v6.2.1"
let base = "https://github.com/ygalbrami/stickcode/releases/download/\(release)"

let package = Package(
    name: "StickCode",
    platforms: [.iOS(.v13)],
    products: [
        .library(name: "StickCode", targets: ["StickCode", "StickCodeCore"]),
        .library(name: "StickCodeKeychain", targets: ["StickCodeKeychain", "StickCode", "StickCodeCore"]),
    ],
    targets: [
        .binaryTarget(name: "StickCodeCore", url: "\(base)/StickCodeCore.xcframework.zip", checksum: "0695a10f353c81767ce0a0ed6276b2d96ff6077ccbdefa6fe0a09c2f8346d215"),
        .binaryTarget(name: "StickCode", url: "\(base)/StickCode.xcframework.zip", checksum: "bca99c01b9db531583e6406838a78be453cb23bca0b2b8b09e0638ea19845f50"),
        .binaryTarget(name: "StickCodeKeychain", url: "\(base)/StickCodeKeychain.xcframework.zip", checksum: "fd613c241edc0ea70666da33c3eeaffd99b4bc6135de99c2f3a457fbb72d4f7e"),
    ]
)
