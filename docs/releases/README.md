# GitHub Releases

Each tagged version gets a **GitHub Release** page with notes for customers and integrators.

| Tag | Notes file | npm package |
|-----|------------|-------------|
| `v6.0.2` | [v6.0.2.md](v6.0.2.md) | `stickcode@6.0.2` |

## How releases are created

1. Update `VERSION`, `CHANGELOG.md`, and add `docs/releases/vX.Y.Z.md`
2. Push to `main`
3. Tag and push:

```bash
git tag -a v6.0.2 -m "StickCode 6.0.2"
git push origin v6.0.2
```

The [release workflow](../../.github/workflows/release.yml) publishes the release using the matching notes file.

See [PUBLISHING.md](../../PUBLISHING.md) for the full checklist.
