/* finish the hash of exactly 20 bytes without adding their length: 0x2c zero bytes fill the
 * block, then the 20-byte result is copied out. */
#include <nitro/cps_hash.h>

#include "../game/cps.h"

extern void ssl_sha1_char_from_long(void *dst, void *src, int n);
extern unsigned char gSha1Padding[64]; /* the hash padding: 0x80, then zeros */
void CPSi_sha1_result_prng(CpsSha1 *c, void *out) {
    CPSi_sha1_calc(c, gSha1Padding + 1, 0x2c);
    ssl_sha1_char_from_long(out, c, 0x14);
}
