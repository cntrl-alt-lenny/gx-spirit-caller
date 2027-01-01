/* Adds `len` bytes to an MD5 sum: fills the block that is begun, then takes whole blocks of 64
 * bytes, and keeps the rest. */
#include "game/cps.h"
extern void CPSi_md5_block(u32 *ctx, void *block);

void CPSi_md5_calc(CpsMd5 *c, unsigned char *data, unsigned int len) {
    unsigned int i;
    unsigned int part;
    unsigned int index;
    unsigned int old;

    old = c->countLow;
    c->countLow = old + (len << 3);
    index = (old >> 3) & 0x3f;
    if (c->countLow < (len << 3)) {
        c->countHigh++;
    }
    part = 64 - index;
    c->countHigh += len >> 29;
    if (len >= part) {
        MI_CpuCopyBytes(data, c->block + index, part);
        index = 0;
        CPSi_md5_block(c->state, c->block);
        for (i = part; i + 63 < len; i += 64) {
            CPSi_md5_block(c->state, data + i);
        }
    } else {
        i = 0;
    }
    MI_CpuCopyBytes(data + i, c->block + index, len - i);
}
