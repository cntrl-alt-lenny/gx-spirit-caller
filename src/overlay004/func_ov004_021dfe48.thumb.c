#pragma thumb on
#include "ov004_warp.h"
/* Starts an MD5 digest. */
void func_ov004_021dfe48(WarpMd5 *md5) {
    md5->count[0] = md5->count[1] = 0;
    md5->state[0] = 0x67452301;
    md5->state[1] = 0xefcdab89;
    md5->state[2] = 0x98badcfe;
    md5->state[3] = 0x10325476;
}
