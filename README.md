# Quick Tracking iOS 统计分析 Swift Package

本仓库提供 Quick Tracking 统计分析和公共基础 SDK，最低支持 iOS 15.0。SwiftPM 产品为 `QTCommonSDK`，Swift 模块为 `QTCommon`。

可选版本为 `1.10.6` 和 `1.10.7`。 [1.10.6 标签](https://github.com/QuickTrackingSDK/QTCommon-iOS-Package/tree/1.10.6) · [1.10.7 标签](https://github.com/QuickTrackingSDK/QTCommon-iOS-Package/tree/1.10.7)

## 在 Xcode 接入

1. 请 Quick Tracking 对接人为接入使用的 GitHub 账号开通本私有仓库的 **Read** 权限。用该账号接受邀请，并在开发机配置 GitHub SSH 密钥。若组织要求 SSO，请为该密钥授权。 [GitHub SSH 配置](https://docs.github.com/en/authentication/connecting-to-github-with-ssh/adding-a-new-ssh-key-to-your-github-account)
2. 在 Xcode 打开 **File → Add Package Dependencies…**，粘贴下方 SSH 地址，选择 **Exact Version** 并填写所需版本。将 `QTCommonSDK` 产品添加到实际运行 SDK 的 App target。
3. 在该 App target 的 **Build Settings → Other Linker Flags** 中保留 `$(inherited)` 和已有参数，为所用构建配置添加 `-ObjC`，以链接 SDK 的 Objective-C 分类。已有 CocoaPods 或手动集成时，移除原来的 QTCommon 链接入口，避免重复链接。 [Quick Tracking iOS SDK 接入说明](https://help.aliyun.com/zh/document_detail/260231.html)

```text
ssh://git@github.com/QuickTrackingSDK/QTCommon-iOS-Package.git
```

## 在 Swift 中初始化

应用确认用户已同意隐私协议后，每次冷启动先配置收数域名，再初始化 QTCommon。AppKey 和主收数域名使用 Quick Tracking 为 App 提供的配置，备用收数域名可传空字符串。 [统计分析基础集成](https://help.aliyun.com/zh/document_detail/260232.html)

```swift
import QTCommon

func startQuickTracking(hasPrivacyConsent: Bool, appKey: String, primaryDomain: String) {
    guard hasPrivacyConsent else { return }
    QTConfigure.setCustomDomain(primaryDomain, standbyDomain: "")
    QTConfigure.initWithAppkey(appKey, channel: "App Store")
}
```

如需 APM 或 A/B 实验，可分别添加对应私有 Swift Package。App 每次启动只调用一次 `QTConfigure.initWithAppkey`。在这次调用前提交 APM 配置，返回后启动 A/B 实验。 [APM Swift Package](https://github.com/QuickTrackingSDK/QTAPM-iOS-Package) · [A/B 实验 Swift Package](https://github.com/QuickTrackingSDK/QTABTest-iOS-Package)
