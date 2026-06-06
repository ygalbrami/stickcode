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
