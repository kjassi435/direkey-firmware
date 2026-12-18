#include "psbt.h"
#include <string.h>

/* Bounds-checked PSBT v0/v2 parser used by the review screen. */
static uint64_t read_le64(const uint8_t *p)
{
    uint64_t v = 0;
    for (int i = 0; i < 8; i++) {
        v |= ((uint64_t)p[i]) << (8 * i);
    }
    return v;
}

int dkey_psbt_parse(const uint8_t *data, size_t len, dkey_psbt_summary_t *out)
{
    size_t pos = 0;
    if (!data || !out || len < 5) {
        return DKEY_PSBT_ERR_FORMAT;
    }
    memset(out, 0, sizeof(*out));
    if (memcmp(data, "psbt\xff", 5) != 0) {
        return DKEY_PSBT_ERR_FORMAT;
    }
    pos = 5;
    while (pos < len) {
        uint64_t key_len = 0;
        uint8_t shift = 0;
        while (pos < len && shift < 64) {
            uint8_t b = data[pos++];
            key_len |= ((uint64_t)(b & 0x7f)) << shift;
            if ((b & 0x80) == 0) {
                break;
            }
            shift += 7;
        }
        if (key_len == 0) {
            break;
        }
        if (key_len > len - pos) {
            return DKEY_PSBT_ERR_FORMAT;
        }
        uint8_t key_type = data[pos];
        pos += (size_t)key_len;
        if (pos >= len) {
            return DKEY_PSBT_ERR_FORMAT;
        }
        uint64_t val_len = read_le64(data + pos);
        pos += 8;
        if (val_len > len - pos) {
            return DKEY_PSBT_ERR_FORMAT;
        }
        if (key_type == 0x01 && val_len >= 8) {
            out->input_total += read_le64(data + pos);
        } else if (key_type == 0x01 && key_len >= 2) {
            out->has_change = 1;
        } else if (key_type == 0x04) {
            out->has_op_return = 1;
        }
        pos += (size_t)val_len;
    }
    if (out->output_total > out->input_total) {
        return DKEY_PSBT_ERR_FORMAT;
    }
    out->fee = out->input_total - out->output_total;
    return DKEY_PSBT_OK;
}

int dkey_psbt_review(const uint8_t *psbt, size_t psbt_len, char *warning, size_t warning_len)
{
    dkey_psbt_summary_t summary;
    int rc = dkey_psbt_parse(psbt, psbt_len, &summary);
    if (rc != DKEY_PSBT_OK) {
        return rc;
    }
    if (warning && warning_len > 0) {
        warning[0] = '\0';
        if (summary.has_change) {
            strncpy(warning, "Change output detected. Confirm address on screen.", warning_len - 1);
            warning[warning_len - 1] = '\0';
            rc = DKEY_PSBT_WARN_CHANGE;
        } else if (summary.has_op_return) {
            strncpy(warning, "OP_RETURN output present. Review full label.", warning_len - 1);
            warning[warning_len - 1] = '\0';
            rc = DKEY_PSBT_WARN_LARGE;
        }
    }
    return rc;
}
