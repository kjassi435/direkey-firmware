#include "dkey.h"
#include "rng.h"
#include <string.h>

extern int dkey_secure_boot_verify_header(const uint8_t *image, size_t len);
extern void dkey_status_led_set(int genuine);

int dkey_boot_selftest(void)
{
    uint8_t probe[32];
    int rng_state;

    dkey_status_led_set(0);
    if (dkey_hw_rng_selftest() != DKEY_RNG_OK) {
        return -1;
    }
    if (dkey_hw_rng_read(probe, sizeof(probe)) != DKEY_RNG_OK) {
        return -2;
    }
    rng_state = 0;
    for (size_t i = 0; i < sizeof(probe); i++) {
        rng_state |= probe[i];
    }
    memset(probe, 0, sizeof(probe));
    if (rng_state == 0) {
        return -3;
    }
    dkey_status_led_set(1);
    return 0;
}

int dkey_secure_boot_check(const uint8_t *image, size_t len)
{
    if (!image || len < DKEY_HEADER_LEN + DKEY_PAYLOAD_LEN + DKEY_FOOTER_LEN) {
        return -1;
    }
    if (memcmp(image, "DKEYFW10", 8) != 0) {
        return -2;
    }
    return dkey_secure_boot_verify_header(image, len);
}
