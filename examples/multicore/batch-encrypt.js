'use strict';

/**
 * Batch encryption — encrypt independent messages concurrently, results in input order.
 *
 * Needs your commercial license: put one *.lic in the project folder (or set STICKCODE_LICENSE_FILE).
 * Worker count is chosen automatically from payload size and host resources. The only
 * override is `singleWorker: true` (compatibility, battery, debugging, thermal control).
 * A single authenticated message is never split across workers.
 *
 * Run:
 *   node node_modules/stickcode/examples/batch-encrypt.js
 *   SINGLE_WORKER=1 node node_modules/stickcode/examples/batch-encrypt.js
 */

const stickcode = require('stickcode');

async function main() {
  await stickcode.initFromFile(); // finds and verifies your .lic
  const messages = Array.from({ length: 8 }, (_, i) => Buffer.from(JSON.stringify({ id: i, body: 'x'.repeat(1000) })));

  const results = await stickcode.encryptBatch(messages, {
    singleWorker: process.env.SINGLE_WORKER === '1',
    maxInFlightBytes: 16 * 1024 * 1024,
  });

  results.forEach((r, i) => {
    if (r.status === 'ok') {
      const same = stickcode.decrypt(r.output).equals(messages[i]);
      console.log(`#${i} ok ${messages[i].length} -> ${r.output.length} bytes, round-trip ${same ? 'OK' : 'FAILED'}`);
    } else {
      console.error(`#${i} ${r.status}`, r.error || '');
      process.exitCode = 1;
    }
  });
}

main().catch((err) => {
  console.error(err.message || err);
  process.exit(1);
});
