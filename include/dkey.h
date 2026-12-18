#ifndef DKEY_H
#define DKEY_H

#include <stdint.h>
#include <stddef.h>

#define DKEY_VERSION "1.0.0"
#define DKEY_MODEL_DKEY7 7u
#define DKEY_MODEL_DKEY5 5u
#define DKEY_HEADER_LEN 128u
#define DKEY_PAYLOAD_LEN 65536u
#define DKEY_FOOTER_LEN 64u

/* Build-time guard: weak RNG fallback is rejected for production builds. */
#if defined(DKEY_USE_WEAK_RNG_FALLBACK) && DKEY_USE_WEAK_RNG_FALLBACK
#error "Weak RNG fallback is disabled in release 1.0.0"
#endif

typedef struct {
    uint8_t model;
    uint8_t version[8];
    uint8_t release_date[10];
    uint8_t source_tree_sha256[32];
} dkey_release_info_t;

int dkey_boot_selftest(void);
int dkey_rng_fill(uint8_t *out, size_t len);
int dkey_seed_condition(const uint8_t *hw_entropy, size_t hw_len,
                        const uint8_t *se1, size_t se1_len,
                        const uint8_t *se2, size_t se2_len,
                        const uint8_t *user_entropy, size_t user_len,
                        uint8_t out[32]);
int dkey_pin_verify(uint32_t *retry_counter, const uint8_t *pin, size_t pin_len);
int dkey_psbt_review(const uint8_t *psbt, size_t psbt_len, char *warning, size_t warning_len);
int dkey_sign_tx(const uint8_t *tx_digest, size_t digest_len, uint8_t signature[64]);

#endif
