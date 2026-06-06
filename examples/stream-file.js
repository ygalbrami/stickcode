'use strict';

/**
 * Streaming API — encrypt and decrypt without loading the full file into memory.
 * Run: node examples/stream-file.js [input-file]
 */

const crypto = require('crypto');
const fs = require('fs');
const path = require('path');
const stickcode = require('stickcode-native');

const inputPath = path.resolve(process.argv[2] || path.join(__dirname, 'fixtures', 'sample.json'));
const outputScnp = inputPath + '.scnp';
const outputRestored = inputPath + '.restored';
const key = crypto.createHash('sha256').update('stickcode-example-key').digest();

async function main() {
  console.log('Input:  ', inputPath);
  console.log('Output: ', outputScnp);

  await stickcode.pipeEncrypt(
    fs.createReadStream(inputPath),
    fs.createWriteStream(outputScnp),
    key,
    { quality: 6 }
  );

  await stickcode.pipeDecrypt(
    fs.createReadStream(outputScnp),
    fs.createWriteStream(outputRestored),
    key
  );

  const origSize = fs.statSync(inputPath).size;
  const packedSize = fs.statSync(outputScnp).size;
  const match = fs.readFileSync(outputRestored).equals(fs.readFileSync(inputPath));

  console.log('Packed bytes:  ', packedSize);
  console.log('Saved:         ', ((1 - packedSize / origSize) * 100).toFixed(1) + '%');
  console.log('Round-trip OK: ', match);

  fs.unlinkSync(outputScnp);
  fs.unlinkSync(outputRestored);
}

main().catch((err) => {
  console.error(err);
  process.exit(1);
});
