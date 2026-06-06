'use strict';

/**
 * CSV transpose preprocessing for better compression on tabular text.
 * Run: node examples/csv-transpose.js
 */

const stickcode = require('stickcode-native');

const csv = [
  'id,name,region,amount',
  '1,Alice,eu-west,10.50',
  '2,Bob,us-east,22.00',
  '3,Cara,ap-south,15.75',
  '4,Dan,il-central,8.20',
].join('\n');

const input = Buffer.from(csv, 'utf8');
const normal = stickcode.encodePipeline(input, { quality: 6, preprocessFlags: 0 });
const transposed = stickcode.encodePipeline(input, {
  quality: 6,
  preprocessFlags: stickcode.FLAGS.TRANSPOSE,
});

console.log('CSV input bytes:   ', input.length);
console.log('Without transpose: ', normal.length);
console.log('With TRANSPOSE:    ', transposed.length);
console.log(
  'Extra saving:      ',
  ((1 - transposed.length / normal.length) * 100).toFixed(1) + '% vs no transpose'
);

const back = stickcode.decodePipeline(transposed);
console.log('Round-trip OK:     ', back.equals(input));
