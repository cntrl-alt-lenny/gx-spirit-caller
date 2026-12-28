/* Ends an MD5 sum: pads it, appends the bit count and writes the 16 bytes to `digest`, which
 * holds the count in between. */
#include <nitro/cps_hash.h>

#include "../game/cps.h"

extern void Cps_CopyMd5ResultBytes(void *dst, const void *src, int size);
extern unsigned int gMd5Padding[16]; /* the padding: the byte 0x80, then zeros */

void CPSi_md5_result(void *context, void *digest) {
    CpsMd5 *md5 = context;
    unsigned int used;
    int padding;

    Cps_CopyMd5ResultBytes(digest, &md5->countLow, 8);

    used = (md5->countLow >> 3) & 0x3f;
    if ((int)used < 56) {
        padding = 56 - used;
    } else {
        padding = 120 - used;
    }
    CPSi_md5_calc(md5, gMd5Padding, padding);

    CPSi_md5_calc(md5, digest, 8);
    Cps_CopyMd5ResultBytes(digest, md5, CPS_MD5_SIZE);
}
