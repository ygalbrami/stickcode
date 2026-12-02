/*
 * StickCode public C ABI, version 1 (PROGRESS.md section 6.9, decisions D23, D24, D25, Task 5).
 *
 * STATUS: NOT PRODUCTION. SC2 is not fully frozen (the pre-authentication compressed-size bound,
 * OQ-12, is still open), the independent review (OQ-18) has not happened and no release gate is open. Error values are
 * provisional until the first release and immutable after it.
 *
 * Conventions (all functions): C99, only these sc_* symbols are exported, every pointer comes with
 * an explicit length or a documented fixed size, the return value is always a code (0 = SC_OK,
 * negative = failure) and data is returned through out-parameters. No function throws or aborts.
 */
#ifndef STICKCODE_SC_H
#define STICKCODE_SC_H

#include <stddef.h>
#include <stdint.h>

#if defined(SC_STATIC)
#define SC_API
#elif defined(_WIN32) || defined(__CYGWIN__)
#if defined(SC_BUILDING_LIBRARY)
#define SC_API __declspec(dllexport)
#else
#define SC_API __declspec(dllimport)
#endif
#elif defined(__GNUC__) || defined(__clang__)
#define SC_API __attribute__((visibility("default")))
#else
#define SC_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define SC_ABI_VERSION 1u

/* Encrypt flags. SC_FLAG_COMPRESS is the only defined bit; any other bit is SC_ERR_BAD_FLAGS. */
#define SC_FLAG_COMPRESS 0x00000001u
/* quality: with SC_FLAG_COMPRESS clear it MUST be SC_QUALITY_DEFAULT; with the flag set,
 * SC_QUALITY_DEFAULT selects the default quality 5 and 0..11 selects that Brotli quality. */
#define SC_QUALITY_DEFAULT (-1)

#define SC_KEY_LEN 32u
#define SC_KEY_ID_LEN 16u
#define SC_DEFAULT_MAX_PLAINTEXT (64u * 1024u * 1024u)
#define SC_HARD_MAX_PLAINTEXT (256u * 1024u * 1024u)
#define SC_MAX_AAD (1024u * 1024u)

/* Result codes (6.8). 0 is success; every other value means "no output". Append-only after release. */
#define SC_OK 0
#define SC_ERR_BAD_ARGUMENT (-1)
#define SC_ERR_TRUNCATED (-2)
#define SC_ERR_BAD_MAGIC (-3)
#define SC_ERR_UNSUPPORTED_VERSION (-4)
#define SC_ERR_UNSUPPORTED_SUITE (-5)
#define SC_ERR_BAD_FLAGS (-6)
#define SC_ERR_KEY_ID_MISMATCH (-7)
#define SC_ERR_BAD_LENGTH (-8)
#define SC_ERR_LIMIT_EXCEEDED (-9)
#define SC_ERR_AUTH_FAILED (-10)
#define SC_ERR_DECOMPRESS_FAILED (-11)
#define SC_ERR_RNG_FAILED (-12)
#define SC_ERR_NOMEM (-13)
#define SC_ERR_INTERNAL (-14)
#define SC_ERR_COMPRESSION_UNAVAILABLE (-15)
#define SC_ERR_CANCELLED (-16)

/* Opaque, immutable after creation. One handle per key (D14); safe for concurrent use. */
typedef struct sc_key sc_key;

/* Extensible limits (append-only). The caller sets struct_size = sizeof(sc_limits). A zero field
 * means the default. See 6.6.2 and 6.9.3. */
typedef struct sc_limits {
  size_t struct_size;
  size_t max_plaintext; /* 0 = SC_DEFAULT_MAX_PLAINTEXT; above SC_HARD_MAX_PLAINTEXT -> BAD_ARGUMENT */
  size_t max_aad;       /* 0 = SC_MAX_AAD; above SC_MAX_AAD -> BAD_ARGUMENT */
} sc_limits;

/* Size of the first three fields: the smallest accepted struct_size. */
#define SC_LIMITS_V1_SIZE (offsetof(sc_limits, max_aad) + sizeof(((sc_limits *)0)->max_aad))

/* Returns SC_ABI_VERSION. */
SC_API uint32_t sc_abi_version(void);

/* Static, NUL-terminated, never NULL, owned by the library. Identifies the build; not parseable. */
SC_API const char *sc_version(void);

/* Static message for any int (unknown codes give "unknown error"); never NULL; never secret data. */
SC_API const char *sc_strerror(int code);

/* Runs the backend known-answer self-test. SC_OK or SC_ERR_INTERNAL. Idempotent, thread-safe. */
SC_API int sc_selftest(void);

/* Key policy (Task 6): sc_key_new accepts ANY 32-byte value, including all-zero bytes, because
 * entropy cannot be inferred from bytes and the format defines only the exact length. It is NOT
 * rejected at run time. Cryptographic callers MUST supply a high-entropy secret (for example 32
 * bytes from the platform CSPRNG); passwords are not keys (there is no password KDF). A
 * deterministic or all-zero key is for tests only and provides no secrecy. */
/* Creates a key handle. key: exactly SC_KEY_LEN bytes of high-entropy secret; key_id: exactly
 * SC_KEY_ID_LEN opaque public bytes chosen by the caller (all-zero is valid). Both are copied; the
 * caller keeps ownership of its buffers and SHOULD wipe its key buffer. *out is set to NULL on
 * entry (once out is non-NULL) and stays NULL on failure. */
SC_API int sc_key_new(const uint8_t *key, size_t key_len, const uint8_t *key_id, size_t key_id_len,
                      sc_key **out);

/* Wipes and releases the handle. NULL is a no-op. Must not race with calls using the handle. */
SC_API void sc_key_free(sc_key *k);

/* Encrypts pt into a new SC2 blob: *out (library-owned, release with sc_free) and *out_len.
 * pt/aad may be NULL only with length 0. limits NULL = defaults. A zero-length plaintext is valid.
 * With SC_FLAG_COMPRESS the plaintext is compressed with Brotli (pinned 1.2.1; fixed parameters: generic
 * mode, window 22, no dictionary; quality 0..11, SC_QUALITY_DEFAULT = 5) and the compressed form
 * is used only when it is STRICTLY smaller; otherwise the plaintext is stored with the compressed
 * flag clear. SC_ERR_COMPRESSION_UNAVAILABLE is returned only by builds without a compressor (the
 * S0 stub). *out = NULL and *out_len = 0 on entry (once both are non-NULL) and on
 * every failure. */
SC_API int sc_encrypt(const sc_key *k, const uint8_t *pt, size_t pt_len, const uint8_t *aad,
                      size_t aad_len, uint32_t flags, int quality, const sc_limits *limits,
                      uint8_t **out, size_t *out_len);

/* Authenticates and decrypts an SC2 blob into *out and *out_len (library-owned, release with sc_free).
 * A zero-length plaintext returns SC_OK with *out_len == 0 and a non-NULL *out. A compressed blob
 * is authenticated FIRST; only then is the Brotli stream decoded, and it must be complete, fully
 * consumed and yield exactly the authenticated original_length, otherwise SC_ERR_DECOMPRESS_FAILED
 * and no output.
 * *out = NULL and *out_len = 0 on entry (once both are non-NULL) and on every failure. */
SC_API int sc_decrypt(const sc_key *k, const uint8_t *blob, size_t blob_len, const uint8_t *aad,
                      size_t aad_len, const sc_limits *limits, uint8_t **out, size_t *out_len);

/* Copies the UNTRUSTED public key_id of a blob (magic, version and suite are checked; nothing is
 * authenticated). key_id_out must be non-NULL with key_id_out_len == SC_KEY_ID_LEN; it is
 * zero-filled on any failure. */
SC_API int sc_peek_key_id(const uint8_t *blob, size_t blob_len, uint8_t *key_id_out,
                          size_t key_id_out_len);

/* Releases an output of sc_encrypt/sc_decrypt after wiping its whole allocation. NULL is a no-op;
 * any other pointer MUST come from this library and not have been freed (undefined otherwise). */
SC_API void sc_free(void *p);

/* Wipes caller-owned memory in a way the compiler may not remove. NULL or len 0 is a no-op. */
SC_API void sc_wipe(void *p, size_t len);

/* Independent-message batch API. This is additive to ABI v1; existing callers are unchanged. */
#define SC_BATCH_SINGLE_WORKER 0x00000001u
typedef struct sc_cancel_token sc_cancel_token;
typedef struct sc_batch_item {
  const uint8_t *plaintext;
  size_t plaintext_len;
  const uint8_t *aad;
  size_t aad_len;
  uint8_t *output;
  size_t output_len;
  int status;
} sc_batch_item;
typedef struct sc_batch_options {
  size_t struct_size;
  uint32_t flags;                 /* only SC_BATCH_SINGLE_WORKER is defined */
  size_t max_in_flight_bytes;     /* 0 = conservative automatic limit */
  sc_cancel_token *cancel_token;  /* NULL = cannot be cancelled */
} sc_batch_options;

/* Creates/cancels/releases a token. Cancellation is cooperative: already-running items may
 * finish, while queued items receive SC_ERR_CANCELLED. The token may be shared by one batch. */
SC_API int sc_cancel_token_new(sc_cancel_token **out);
SC_API void sc_cancel_token_cancel(sc_cancel_token *token);
SC_API void sc_cancel_token_free(sc_cancel_token *token);

/* Processes items in input order, using independent workers internally. Results stay in the same
 * item array; each successful output is library-owned and must be released with sc_free. The
 * function returns SC_OK only when every item succeeds, SC_ERR_CANCELLED if cancellation occurred,
 * or SC_ERR_INTERNAL for a batch-level failure; inspect item.status for each item. No numeric worker
 * count is exposed. */
SC_API int sc_encrypt_batch(const sc_key *k, sc_batch_item *items, size_t item_count,
                            uint32_t flags, int quality, const sc_limits *limits,
                            const sc_batch_options *options);

#ifdef __cplusplus
}
#endif

#endif /* STICKCODE_SC_H */
