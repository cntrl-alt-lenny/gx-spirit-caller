#include "../game/digest_padding.h"
#include "../game/cps.h"
#include "../game/secure_session.h"
#include <nitro/cps_hash.h>

/* Pads to 56 bytes of a block, adds the 8 bytes of the bit count and writes the digest. */
void CPSi_sha1_result(void *context, void *digest) {
    unsigned int countLow;
    int used;
    int padding;

    ssl_sha1_char_from_long(digest, &((CpsSha1 *)context)->countHigh, 8);

    countLow = ((CpsSha1 *)context)->countLow;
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
