#include <nitro/cps_hash.h>

/* The context, as far as this file reads it: CPSi_sha1_calc counts the bits from 0x14 on. */
typedef struct {
    unsigned char state[0x14];
    unsigned int countHigh;
    unsigned int countLow;      /* 0x18 */
} Sha1Context;

extern void ssl_sha1_char_from_long(void *dst, void *src, int n);
extern unsigned char gSha1Padding[64];

/* Pads to 56 bytes of a block, adds the 8 bytes of the bit count and writes the digest. */
void CPSi_sha1_result(void *context, void *digest) {
    unsigned int countLow;
    int used;
    int padding;

    ssl_sha1_char_from_long(digest, &((Sha1Context *)context)->countHigh, 8);

    countLow = ((Sha1Context *)context)->countLow;
    used = (countLow >> 3) & 0x3f;
    if (used < 0x38) {
        padding = 0x38 - used;
    } else {
        padding = 0x78 - used;
    }
    CPSi_sha1_calc(context, gSha1Padding, padding);

    CPSi_sha1_calc(context, digest, 8);
    ssl_sha1_char_from_long(digest, context, 0x14);
}
