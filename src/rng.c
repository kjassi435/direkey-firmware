#include "rng.h"
#include <string.h>

/* Hardware RNG peripheral registers (model-independent abstraction). */
extern int dkey_soc_trng_ready(void);
extern int dkey_soc_trng_read(uint8_t *out, size_t len);
extern int dkey_se1_trng_read(uint8_t *out, size_t len);
extern int dkey_se2_trng_read(uint8_t *out, size_t len);

int dkey_hw_rng_read(uint8_t *out, size_t len)
{
    size_t offset = 0;
    if (!out || len == 0) {
        return DKEY_RNG_FAIL;
    }
    while (offset < len) {
        uint8_t se1[32];
        uint8_t se2[32];
        size_t chunk = len - offset;
        if (chunk > 32) {
            chunk = 32;
        }
        if (!dkey_soc_trng_ready() ||
            dkey_soc_trng_read(out + offset, chunk) != 0 ||
            dkey_se1_trng_read(se1, chunk) != 0 ||
            dkey_se2_trng_read(se2, chunk) != 0) {
            return DKEY_RNG_FAIL;
        }
        /* Mix all three independent sources; never fall back to a weak PRNG. */
        for (size_t i = 0; i < chunk; i++) {
            uint8_t mixed = (uint8_t)(out[offset + i] ^ se1[i] ^ se2[i]);
            out[offset + i] = mixed;
        }
        offset += chunk;
        memset(se1, 0, sizeof(se1));
        memset(se2, 0, sizeof(se2));
    }
    return DKEY_RNG_OK;
}

int dkey_hw_rng_selftest(void)
{
    uint8_t a[32];
    uint8_t b[32];
    uint8_t diff = 0;
    if (dkey_hw_rng_read(a, sizeof(a)) != DKEY_RNG_OK) {
        return DKEY_RNG_FAIL;
    }
    if (dkey_hw_rng_read(b, sizeof(b)) != DKEY_RNG_OK) {
        return DKEY_RNG_FAIL;
    }
    for (size_t i = 0; i < sizeof(a); i++) {
        diff |= (uint8_t)(a[i] ^ b[i]);
    }
    memset(a, 0, sizeof(a));
    memset(b, 0, sizeof(b));
    return diff == 0 ? DKEY_RNG_FAIL : DKEY_RNG_OK;
}

void dkey_hw_rng_poison_weak_symbol(void)
{
    /* The weak fallback symbol is not linked in release 1.0.0. */
}
