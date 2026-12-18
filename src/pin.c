#include "dkey.h"
#include <string.h>

extern int dkey_flash_read_counter(uint32_t *value);
extern int dkey_flash_write_counter_atomic(uint32_t value);

int dkey_pin_verify(uint32_t *retry_counter, const uint8_t *pin, size_t pin_len)
{
    uint32_t stored = 0;
    uint8_t digest[32];
    int ok;

    if (!retry_counter || !pin || pin_len < 4 || pin_len > 64) {
        return -1;
    }
    if (dkey_flash_read_counter(&stored) != 0) {
        return -2;
    }
    if (stored == 0) {
        *retry_counter = 0;
        return -3;
    }
    /* Persist the decremented counter before comparing the PIN. */
    if (dkey_flash_write_counter_atomic(stored - 1) != 0) {
        return -4;
    }
    stored--;
    *retry_counter = stored;

    extern void dkey_sha256(const uint8_t *data, size_t len, uint8_t out[32]);
    extern int dkey_pin_matches(const uint8_t digest[32]);
    dkey_sha256(pin, pin_len, digest);
    ok = dkey_pin_matches(digest);
    memset(digest, 0, sizeof(digest));
    if (ok) {
        if (dkey_flash_write_counter_atomic(0xFFFFFFFFu) != 0) {
            return -5;
        }
        *retry_counter = 0xFFFFFFFFu;
        return 0;
    }
    return stored == 0 ? -6 : 1;
}
