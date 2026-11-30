# Publishing to GitHub

This file has moved. See **[PUBLISHING.md](PUBLISHING.md)** for the full English guide.

Quick steps:

```bash
git init && git add . && git commit -m "StickCode public showcase"
git remote add origin git@github.com:ygalbrami/stickcode.git
git push -u origin main
git tag -a v6.0.2 -m "StickCode 6.0.2"
git push origin v6.0.2
```

Release notes: [docs/releases/v6.0.2.md](docs/releases/v6.0.2.md)

---

**iOS SDK:** the binary release assets, tag `v6.1.0-beta.1` and the owner checklist are described in [PUBLISHING.md](PUBLISHING.md#ios-sdk-binary-release-assets) and [ios/README.md](ios/README.md).

**Mobile examples:** [examples/mobile/](examples/mobile/) (iOS Swift Package Manager and CocoaPods; Android placeholder). They reference the public release `v6.1.0-beta.1` only. Version streams: npm `6.0.19` ([VERSION](VERSION)) and iOS SDK `6.1.0-beta.1` ([ios/VERSION](ios/VERSION)) are separate.
