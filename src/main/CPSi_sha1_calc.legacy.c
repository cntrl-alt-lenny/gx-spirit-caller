/* Adds `len` bytes to a SHA-1 sum: fills the block that is begun, then takes whole blocks of 64
 * bytes, and keeps the rest. */
#include "game/cps.h"

extern void CPSi_sha1_block(u32 *state, unsigned char *block);

void CPSi_sha1_calc(CpsSha1 *context, unsigned char *data, unsigned int len) {
    unsigned int old;
    unsigned int part;
    unsigned int index;
    unsigned int i;

    old = context->countLow;
    context->countLow = old + (len << 3);
    index = (old >> 3) & 0x3f;
    if (context->countLow < (len << 3)) {
        context->countHigh++;
    }
    part = 64 - index;
    context->countHigh += len >> 29;
    if (len >= part) {
        MI_CpuCopyBytes(data, context->block + index, part);
        index = 0;
        CPSi_sha1_block(context->state, context->block);
        for (i = part; i + 63 < len; i += 64) {
            CPSi_sha1_block(context->state, data + i);
        }
    } else {
        i = 0;
    }
    MI_CpuCopyBytes(data + i, context->block + index, len - i);
}
