'use strict';

/**
 * Commercial license + device binding (production path).
 * Run: STICKCODE_LICENSE_FILE=/path/to/license.json node examples/license-init.js
 */

const fs = require('fs');
const stickcode = require('stickcode-native');

async function main() {
  const licensePath = process.env.STICKCODE_LICENSE_FILE;
  if (!licensePath) {
    console.error('Set STICKCODE_LICENSE_FILE to your RSA license JSON path.');
    process.exit(1);
  }

  const license = JSON.parse(fs.readFileSync(licensePath, 'utf8'));
  await stickcode.init(license);

  const payload = Buffer.from(JSON.stringify({ hello: 'world', ts: Date.now() }), 'utf8');
  const packed = stickcode.encrypt(payload, { quality: 6 });
  const restored = stickcode.decrypt(packed);

  console.log('Machine ID:', stickcode.getMachineId());
  console.log('Features:', stickcode.getLicenseFeatures());
  console.log('Round-trip OK:', restored.equals(payload));
}

main().catch((err) => {
  console.error(err.message || err);
  process.exit(1);
});
