#ifndef DKEY_PSBT_H
#define DKEY_PSBT_H

#include <stdint.h>
#include <stddef.h>

#define DKEY_PSBT_OK 0
#define DKEY_PSBT_ERR_FORMAT 1
#define DKEY_PSBT_WARN_CHANGE 2
#define DKEY_PSBT_WARN_LARGE 4

typedef struct {
    uint64_t input_total;
    uint64_t output_total;
    uint64_t fee;
    uint32_t output_count;
    uint8_t has_change;
    uint8_t has_op_return;
} dkey_psbt_summary_t;

int dkey_psbt_parse(const uint8_t *data, size_t len, dkey_psbt_summary_t *out);

#endif
