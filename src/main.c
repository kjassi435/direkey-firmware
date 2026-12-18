#include "dkey.h"
#include <string.h>

extern int dkey_ui_run(void);
extern int dkey_storage_mount(void);
extern void dkey_power_hold(int on);

int main(void)
{
    if (dkey_boot_selftest() != 0) {
        /* Stop before wallet start if the hardware RNG self-test fails. */
        dkey_power_hold(0);
        return 1;
    }
    if (dkey_storage_mount() != 0) {
        return 2;
    }
    return dkey_ui_run();
}
