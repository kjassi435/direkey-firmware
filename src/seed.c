#include "dkey.h"
#include "rng.h"
#include <string.h>

/* Minimal SHA-256 compression is provided by the hardware crypto block. */
extern void dkey_sha256(const uint8_t *data, size_t len, uint8_t out[32]);

int dkey_seed_condition(const uint8_t *hw_entropy, size_t hw_len,
                        const uint8_t *se1, size_t se1_len,
                        const uint8_t *se2, size_t se2_len,
                        const uint8_t *user_entropy, size_t user_len,
                        uint8_t out[32])
{
    uint8_t buf[256];
    size_t pos = 0;

    if (!hw_entropy || hw_len == 0 || !se1 || se1_len == 0 ||
        !se2 || se2_len == 0 || !user_entropy || user_len == 0 || !out) {
        return -1;
    }
    if (hw_len + se1_len + se2_len + user_len > sizeof(buf)) {
        return -2;
    }
    memcpy(buf + pos, hw_entropy, hw_len); pos += hw_len;
    memcpy(buf + pos, se1, se1_len); pos += se1_len;
    memcpy(buf + pos, se2, se2_len); pos += se2_len;
    memcpy(buf + pos, user_entropy, user_len); pos += user_len;

    dkey_sha256(buf, pos, out);
    memset(buf, 0, sizeof(buf));
    return 0;
}
