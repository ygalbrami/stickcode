/* StickCode multi-core batch example (C core).
 * Encrypts independent messages in parallel; results stay in input order.
 * Run normally for automatic worker selection, or pass --single-worker to turn parallelism off. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "stickcode/sc.h"

#define COUNT 8
#define MSG_LEN 1000

int main(int argc, char **argv) {
  const int single = argc > 1 && strcmp(argv[1], "--single-worker") == 0;

  uint8_t secret[SC_KEY_LEN], key_id[SC_KEY_ID_LEN] = {0};
  for (size_t i = 0; i < sizeof secret; i++) secret[i] = (uint8_t)(i * 7 + 1); /* demo only: use a CSPRNG key */
  sc_key *key = NULL;
  if (sc_key_new(secret, sizeof secret, key_id, sizeof key_id, &key) != SC_OK) return 1;

  static uint8_t plain[COUNT][MSG_LEN];
  sc_batch_item items[COUNT];
  memset(items, 0, sizeof items);
  for (int i = 0; i < COUNT; i++) {
    memset(plain[i], 'a' + i, MSG_LEN);
    items[i].plaintext = plain[i];
    items[i].plaintext_len = MSG_LEN;
  }

  sc_batch_options opt;
  memset(&opt, 0, sizeof opt);
  opt.struct_size = sizeof opt;
  if (single) opt.flags = SC_BATCH_SINGLE_WORKER; /* the ONLY worker setting that exists */

  int rc = sc_encrypt_batch(key, items, COUNT, SC_FLAG_COMPRESS, SC_QUALITY_DEFAULT, NULL, &opt);
  int bad = rc != SC_OK;
  for (int i = 0; i < COUNT; i++) {
    uint8_t *back = NULL;
    size_t back_len = 0;
    int ok = items[i].status == SC_OK &&
             sc_decrypt(key, items[i].output, items[i].output_len, NULL, 0, NULL, &back, &back_len) == SC_OK &&
             back_len == MSG_LEN && memcmp(back, plain[i], MSG_LEN) == 0;
    printf("#%d %s %d -> %zu bytes, round-trip %s\n", i, single ? "single" : "auto", MSG_LEN,
           items[i].output_len, ok ? "OK" : "FAILED");
    bad |= !ok;
    sc_free(back);
    sc_free(items[i].output);
  }
  sc_wipe(secret, sizeof secret);
  sc_key_free(key);
  return bad ? 1 : 0;
}
