// swift-tools-version: 5.6
import PackageDescription

let package = Package(
    name: "QTCommon-iOS-Package",
    platforms: [.iOS(.v15)],
    products: [.library(name: "QTCommonSDK", targets: ["QTCommonLinkage"])],
    targets: [
        .binaryTarget(name: "QTCommon", path: "Artifacts/QTCommon.xcframework"),
        .target(
            name: "QTCommonLinkage",
            dependencies: ["QTCommon"],
            linkerSettings: [
                .linkedFramework("CoreTelephony"),
                .linkedFramework("SystemConfiguration"),
                .linkedLibrary("sqlite3"),
                .linkedLibrary("z"),
                .linkedLibrary("c++"),
            ]
        ),
    ]
)
