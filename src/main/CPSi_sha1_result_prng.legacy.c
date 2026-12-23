/* CPSi_sha1_result_prng: finish the hash of exactly 20 bytes without adding their length: 0x2c zero bytes fill the block, then the
 * 20-byte result is copied out. */
#include <nitro/cps_hash.h>

typedef struct {
    unsigned char _pad_00[0x14];
    unsigned int count_hi;
    unsigned int count_lo;
    unsigned char buf[64];
} Ctx;
extern void ssl_sha1_char_from_long(void *dst, void *src, int n);
extern unsigned char data_021020b4[64];     /* the hash padding: 0x80, then zeros */

void CPSi_sha1_result_prng(Ctx *c, void *out) {
    CPSi_sha1_calc(c, data_021020b4 + 1, 0x2c);
    ssl_sha1_char_from_long(out, c, 0x14);
}
