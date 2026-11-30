# Third-Party Notices

**StickCode itself is proprietary software** (see [LICENSE.md](LICENSE.md)).
The notices below apply only to components embedded or linked in the distributed npm package, not to StickCode as a whole.

---

## Brotli

StickCode bundles and links against the [Brotli](https://github.com/google/brotli) compression library (Google / Brotli Authors).

Copyright (c) 2009, 2010, 2013-2016 by the Brotli Authors.

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

Source: https://github.com/google/brotli

---

## OpenSSL (AES-GCM)

The native addon may link against **OpenSSL** for AES-256-GCM. OpenSSL 3.x is licensed under the Apache License 2.0. See your system's OpenSSL installation for the applicable license text.

---

## iOS SDK (binary release assets, `ios/`)

The iOS XCFrameworks statically contain, besides StickCode's own code:

- **OpenSSL 3.5.9** (`libcrypto`, AES-256-GCM, CSPRNG) — Apache License 2.0, https://www.openssl.org/source/license.html
- **Brotli 1.2.1** — MIT License (text above), https://github.com/google/brotli

The licence texts are in [ios/licenses/](ios/licenses/) (`OpenSSL-Apache-2.0.txt` — identical to `LICENSE.txt` of the pinned `openssl-3.5.9.tar.gz`, which contains no `NOTICE` file —, `Brotli-MIT.txt`) and inside the CocoaPods bundle zip.

Apache-2.0 attribution for OpenSSL: "This product includes software developed by the OpenSSL Project." The complete Apache License 2.0
text is at https://www.apache.org/licenses/LICENSE-2.0.txt.

---

## Node.js ecosystem (runtime)

Published package runtime dependency:

- **node-gyp-build** — prebuild loader (MIT)

Development tooling (not shipped to end users) may include additional packages listed in the vendor's private build environment.
