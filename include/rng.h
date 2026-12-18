#ifndef DKEY_RNG_H
#define DKEY_RNG_H

#include <stdint.h>
#include <stddef.h>

#define DKEY_RNG_OK 0
#define DKEY_RNG_FAIL 1

/* Hardware TRNG path for both secure elements. */
int dkey_hw_rng_read(uint8_t *out, size_t len);
int dkey_hw_rng_selftest(void);
void dkey_hw_rng_poison_weak_symbol(void);

#endif
