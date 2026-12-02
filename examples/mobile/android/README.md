# Android example — StickCode 6.2.1

The verified Android AAR will be published in the [v6.2.1 GitHub release](https://github.com/ygalbrami/stickcode/releases/tag/v6.2.1).
It supports Android API 21+ and includes `arm64-v8a`, `armeabi-v7a`, `x86_64` and `x86`.

## Add the AAR

Download `StickCode-6.2.1.aar` and place it in your app's `libs/` directory:

```kotlin
repositories {
    flatDir { dirs("libs") }
}

dependencies {
    implementation(files("libs/StickCode-6.2.1.aar"))
}
```

The Java API is in `com.stickcode.core`. Verify the downloaded artifact against `SHA256SUMS` before shipping it.
The release AAR is a binary distribution; the native source remains in the private build workspace.

For mobile today, see the iOS examples: [`../ios-swiftpm/`](../ios-swiftpm/), [`../ios-cocoapods/`](../ios-cocoapods/).
