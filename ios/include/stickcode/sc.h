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

/* ---- SC2S: chunked authenticated streaming (additive to ABI v1; the SC2 format is unchanged) -------
 * Data of any size is processed in chunks of 2^chunk_log2 bytes (default 4 MiB). Every chunk is
 * compressed on its own (Brotli, optional), sealed on its own (AES-256-GCM, unique per-stream key,
 * counter-based chunk position) and bound to the stream header, its index, a final-chunk marker and
 * the caller's AAD. Memory depends on the chunk size and the caller's buffers, never on the total
 * size. Only independent chunks are processed in parallel; a chunk is never split. A stream is
 * complete only when sc_stream_decrypt_finish returns SC_OK: plaintext handed out earlier is
 * authentic per chunk, but a missing tail is detected only there (SC_ERR_TRUNCATED).
 * Practical limits: at most 2^32 chunks per stream (16 PiB at 4 MiB), plus storage and platform
 * limits. The one-shot sc_encrypt / sc_decrypt limits are unchanged. */
#define SC_STREAM_HEADER_LEN 71u
#define SC_STREAM_MIN_CHUNK_LOG2 16u
#define SC_STREAM_MAX_CHUNK_LOG2 24u
#define SC_STREAM_DEFAULT_CHUNK_LOG2 22u
/* Largest size of one sealed record (length field, mode byte, data, tag) for a chunk_log2. */
#define SC_STREAM_RECORD_MAX(chunk_log2) ((((size_t)1) << (chunk_log2)) + 21u)
#define SC_STREAM_SINGLE_WORKER 0x00000001u /* process chunks one at a time (no parallelism) */
#define SC_STREAM_NO_COMPRESS 0x00000002u   /* store chunks without Brotli */

typedef struct sc_stream_options {
  size_t struct_size;            /* sizeof(sc_stream_options) */
  uint32_t flags;                /* SC_STREAM_* bits only */
  uint32_t chunk_log2;           /* 0 = SC_STREAM_DEFAULT_CHUNK_LOG2; else 16..24; encryption only */
  int quality;                   /* SC_QUALITY_DEFAULT (5) or 0..11; must be default with NO_COMPRESS */
  sc_cancel_token *cancel_token; /* NULL = cannot be cancelled */
} sc_stream_options;

typedef struct sc_stream_encryptor sc_stream_encryptor;
typedef struct sc_stream_decryptor sc_stream_decryptor;

/* options NULL = defaults. aad (optional, at most SC_MAX_AAD) is bound into every chunk; the
 * decryptor must be given the same bytes. *out is NULL on failure. */
SC_API int sc_stream_encryptor_new(const sc_key *k, const uint8_t *aad, size_t aad_len,
                                   const sc_stream_options *options, sc_stream_encryptor **out);
SC_API void sc_stream_encryptor_free(sc_stream_encryptor *e);
/* Chunk size in bytes chosen for this stream (a power of two). */
SC_API size_t sc_stream_encryptor_chunk_size(const sc_stream_encryptor *e);

/* Consumes input and produces output records. *consumed <= in_len says how much input was taken;
 * call again with the rest. out_cap must be at least SC_STREAM_HEADER_LEN + SC_STREAM_RECORD_MAX(
 * chunk_log2); a bigger buffer lets several chunks be sealed in parallel (automatic, up to 8
 * workers). The first call that produces output starts with the header. Output may be empty while
 * data is buffered. On any error the object becomes unusable and the same error is returned. */
SC_API int sc_stream_encrypt_update(sc_stream_encryptor *e, const uint8_t *in, size_t in_len,
                                    size_t *consumed, uint8_t *out, size_t out_cap, size_t *out_len);
/* Seals the remaining data as the final chunk (an empty stream gets one empty final chunk). Same
 * out_cap rule. After SC_OK the stream is complete and the object accepts nothing more. */
SC_API int sc_stream_encrypt_finish(sc_stream_encryptor *e, uint8_t *out, size_t out_cap,
                                    size_t *out_len);

/* The sc_key must stay valid (not freed) until the decryptor is freed; the encryptor copies what it needs. */
SC_API int sc_stream_decryptor_new(const sc_key *k, const uint8_t *aad, size_t aad_len,
                                   const sc_stream_options *options, sc_stream_decryptor **out);
/* Resumes at a record boundary: header is the SC_STREAM_HEADER_LEN bytes the stream started with;
 * the next input byte is the first byte of the record with index next_index (see
 * sc_stream_decrypt_position). Each later record is still authenticated for its own index; the
 * skipped records are not re-verified. Resume exists for decryption only: re-encrypting a chunk
 * index with different data would reuse a (key, position) pair, so there is no encryptor resume. */
SC_API int sc_stream_decryptor_resume(const sc_key *k, const uint8_t *aad, size_t aad_len,
                                      const uint8_t *header, size_t header_len, uint32_t next_index,
                                      const sc_stream_options *options, sc_stream_decryptor **out);
SC_API void sc_stream_decryptor_free(sc_stream_decryptor *d);
/* Chunk size in bytes; 0 until the header has been read. out_cap of decrypt_update must be at least
 * this (more allows parallel opening of several chunks). */
SC_API size_t sc_stream_decryptor_chunk_size(const sc_stream_decryptor *d);
SC_API int sc_stream_decrypt_update(sc_stream_decryptor *d, const uint8_t *in, size_t in_len,
                                    size_t *consumed, uint8_t *out, size_t out_cap, size_t *out_len);
/* SC_OK only if the header and the final chunk were seen and nothing is left over; otherwise
 * SC_ERR_TRUNCATED (or the earlier sticky error). */
SC_API int sc_stream_decrypt_finish(sc_stream_decryptor *d);
/* At a record boundary (no partial record buffered): *next_index is the index of the next record and
 * *offset the number of input bytes this decryptor has consumed so far. SC_ERR_BAD_ARGUMENT when a
 * partial record is buffered. */
SC_API int sc_stream_decrypt_position(const sc_stream_decryptor *d, uint32_t *next_index,
                                      uint64_t *offset);

#ifdef __cplusplus
}
#endif

#endif /* STICKCODE_SC_H */
