'use strict';

/**
 * Compression only — Brotli pipeline without AES.
 * Run: node examples/compress-only.js
 */

const fs = require('fs');
const path = require('path');
const stickcode = require('stickcode-native');

const fixture = path.join(__dirname, 'fixtures', 'sample.json');
const input = fs.readFileSync(fixture);

const compressed = stickcode.encodePipeline(input, { quality: 6 });
const restored = stickcode.decodePipeline(compressed);

console.log('encodePipeline / decodePipeline');
console.log('Input bytes:     ', input.length);
console.log('Compressed bytes:', compressed.length);
console.log('Saved:           ', ((1 - compressed.length / input.length) * 100).toFixed(1) + '%');
console.log('Round-trip OK:   ', restored.equals(input));

const blob = stickcode.compressOnly(input, { quality: 6 });
const fromBlob = stickcode.decrypt(blob, Buffer.alloc(32, 0));

console.log('\ncompressOnly blob');
console.log('Blob bytes:      ', blob.length);
console.log('Round-trip OK:   ', fromBlob.equals(input));
