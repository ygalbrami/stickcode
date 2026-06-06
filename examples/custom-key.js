'use strict';

/**
 * Custom key from passphrase or STICK_KEY env.
 * Run: STICK_KEY="my-secret" node examples/custom-key.js
 */

const crypto = require('crypto');
const fs = require('fs');
const path = require('path');
const stickcode = require('stickcode-native');

function deriveKey(passphrase) {
  return crypto.createHash('sha256').update(passphrase).digest();
}

const passphrase = process.env.STICK_KEY || 'change-me-in-production';
const key = deriveKey(passphrase);
const fixture = path.join(__dirname, 'fixtures', 'sample.json');
const input = fs.readFileSync(fixture);

const packed = stickcode.encrypt(input, key, { quality: 6 });
const restored = stickcode.decrypt(packed, deriveKey(passphrase));

console.log('Passphrase set: ', process.env.STICK_KEY ? 'yes (STICK_KEY)' : 'no (placeholder)');
console.log('Packed bytes:   ', packed.length);
console.log('Round-trip OK:  ', restored.equals(input));
