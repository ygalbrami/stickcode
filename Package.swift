// swift-tools-version:5.5
// StickCode iOS SDK (binary-only) for Swift Package Manager. Generated with the release assets of tag v6.3.0.
// SwiftPM requires this file at the repository root. Add: .package(url: "https://github.com/ygalbrami/stickcode", exact: "6.3.0")
import PackageDescription

let release = "v6.3.0"
let base = "https://github.com/ygalbrami/stickcode/releases/download/\(release)"

let package = Package(
    name: "StickCode",
    platforms: [.iOS(.v13)],
    products: [
        .library(name: "StickCode", targets: ["StickCode", "StickCodeCore"]),
        .library(name: "StickCodeKeychain", targets: ["StickCodeKeychain", "StickCode", "StickCodeCore"]),
    ],
    targets: [
        .binaryTarget(name: "StickCodeCore", url: "\(base)/StickCodeCore.xcframework.zip", checksum: "06af5ac5ba4714e44ab1653f169cb963a097ce8ba5a469cb63d2d451b873f26f"),
        .binaryTarget(name: "StickCode", url: "\(base)/StickCode.xcframework.zip", checksum: "86c860235f6e80449f0a9ecc20bc697fd05a8edcb5aba5fe11a82bd86f1d4f1e"),
        .binaryTarget(name: "StickCodeKeychain", url: "\(base)/StickCodeKeychain.xcframework.zip", checksum: "f7a4fb879b0234240808e573316fd86119efea62c287dbaab77a4eb3a8c94f25"),
    ]
)
