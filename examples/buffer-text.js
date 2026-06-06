'use strict';

/**
 * Buffer API — encrypt and decrypt text held in memory.
 * Requires: npm install stickcode
 * Run: node examples/buffer-text.js
 */

const crypto = require('crypto');
const fs = require('fs');
const path = require('path');
const stickcode = require('stickcode-native');

const fixture = path.join(__dirname, 'fixtures', 'sample.json');
const key = crypto.createHash('sha256').update('stickcode-example-key').digest();

const input = fs.readFileSync(fixture);
console.log('Input: ', fixture);
console.log('Bytes: ', input.length);

const packed = stickcode.encrypt(input, key, { quality: 6 });
const restored = stickcode.decrypt(packed, key);

console.log('Packed bytes:  ', packed.length);
console.log('Saved:         ', ((1 - packed.length / input.length) * 100).toFixed(1) + '%');
console.log('Round-trip OK: ', restored.equals(input));
