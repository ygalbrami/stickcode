// swift-tools-version:5.5
// StickCode iOS SDK (binary-only) for Swift Package Manager. Generated with the release assets of tag v6.2.2.
// SwiftPM requires this file at the repository root. Add: .package(url: "https://github.com/ygalbrami/stickcode", exact: "6.2.2")
import PackageDescription

let release = "v6.2.2"
let base = "https://github.com/ygalbrami/stickcode/releases/download/\(release)"

let package = Package(
    name: "StickCode",
    platforms: [.iOS(.v13)],
    products: [
        .library(name: "StickCode", targets: ["StickCode", "StickCodeCore"]),
        .library(name: "StickCodeKeychain", targets: ["StickCodeKeychain", "StickCode", "StickCodeCore"]),
    ],
    targets: [
        .binaryTarget(name: "StickCodeCore", url: "\(base)/StickCodeCore.xcframework.zip", checksum: "f0250e4b953e3b6b5298824903ddee8cc5752fb706b46a5f9b8c6d815f90b545"),
        .binaryTarget(name: "StickCode", url: "\(base)/StickCode.xcframework.zip", checksum: "3707bb412396ac2fe761c0beb3d7c410361a895d3e9562d8b1d6c96392706882"),
        .binaryTarget(name: "StickCodeKeychain", url: "\(base)/StickCodeKeychain.xcframework.zip", checksum: "c4d0307c3b4ba1e8426839d2b8b1fad659b4361e9f5d255719d4f3eb7eb07328"),
    ]
)
