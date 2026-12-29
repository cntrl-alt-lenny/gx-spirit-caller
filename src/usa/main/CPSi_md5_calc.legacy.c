/* CPSi_md5_calc: feed len bytes to a 64-byte block hash (MD5-style update):
 * bump the bit count, top up the pending block, run whole blocks, keep the rest. */
#include "../game/cps.h"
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
