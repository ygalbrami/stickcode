'use strict';

/**
 * Commercial license + device binding (production path).
 * Auto-finds license.lic — see docs/installation.md
 */

const stickcode = require('stickcode-native');

async function main() {
  const licensePath = await stickcode.initFromFile();
  console.log('License:', licensePath);
  console.log('Machine ID:', stickcode.getMachineId());
  console.log('Features:', stickcode.getLicenseFeatures());
}

main().catch((err) => {
  console.error(err.message || err);
  process.exit(1);
});
