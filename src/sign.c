#include "dkey.h"
#include <string.h>

extern void dkey_sha256(const uint8_t *data, size_t len, uint8_t out[32]);
extern int dkey_se_ecdsa_sign(uint8_t se_slot, const uint8_t digest[32], uint8_t sig[64]);
extern int dkey_se_rfc6979_nonce(uint8_t se_slot, const uint8_t key[32],
                                const uint8_t digest[32], uint8_t nonce[32]);

int dkey_sign_tx(const uint8_t *tx_digest, size_t digest_len, uint8_t signature[64])
{
    uint8_t d[32];
    uint8_t nonce[32];
    uint8_t key[32];
    int rc;

    if (!tx_digest || digest_len == 0 || !signature) {
        return -1;
    }
    dkey_sha256(tx_digest, digest_len, d);
    if (dkey_se_rfc6979_nonce(0, key, d, nonce) != 0) {
        memset(d, 0, sizeof(d));
        return -2;
    }
    rc = dkey_se_ecdsa_sign(0, d, signature);
    memset(d, 0, sizeof(d));
    memset(nonce, 0, sizeof(nonce));
    memset(key, 0, sizeof(key));
    return rc;
}
