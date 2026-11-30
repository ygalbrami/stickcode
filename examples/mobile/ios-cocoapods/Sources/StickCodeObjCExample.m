@import Foundation;
@import Security;
@import StickCodeCore;          // module of the C ABI (sc.h), shipped by the StickCode pod
#import "StickCodeObjCExample.h"

int StickCodeObjCExample(void) {
    if (sc_abi_version() != SC_ABI_VERSION) return 1;

    uint8_t secret[SC_KEY_LEN], keyId[SC_KEY_ID_LEN];                       // 32 secret bytes + 16-byte public id
    if (SecRandomCopyBytes(kSecRandomDefault, sizeof secret, secret) != errSecSuccess) return 2;
    if (SecRandomCopyBytes(kSecRandomDefault, sizeof keyId, keyId) != errSecSuccess) return 2;

    sc_key *key = NULL;
    if (sc_key_new(secret, sizeof secret, keyId, sizeof keyId, &key) != SC_OK) return 3;
    sc_wipe(secret, sizeof secret);                                         // the handle keeps its own copy

    const uint8_t message[] = "hello from Objective-C";
    uint8_t *blob = NULL, *plain = NULL; size_t blobLen = 0, plainLen = 0;
    int rc = sc_encrypt(key, message, sizeof message, NULL, 0, SC_FLAG_COMPRESS, 5, NULL, &blob, &blobLen);
    int result = rc == SC_OK ? 0 : 4;

    if (result == 0) {
        rc = sc_decrypt(key, blob, blobLen, NULL, 0, NULL, &plain, &plainLen);
        if (rc != SC_OK || plainLen != sizeof message) result = 5;
    }
    if (result == 0) {                                                      // corrupted data must be rejected
        uint8_t *copy = malloc(blobLen); memcpy(copy, blob, blobLen); copy[blobLen - 1] ^= 1;
        uint8_t *none = NULL; size_t noneLen = 0;
        if (sc_decrypt(key, copy, blobLen, NULL, 0, NULL, &none, &noneLen) != SC_ERR_AUTH_FAILED) result = 6;
        free(copy); sc_free(none);
    }
    sc_free(plain); sc_free(blob);                                          // sc_free wipes before releasing
    sc_key_free(key);
    return result;
}
