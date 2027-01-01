/* Starts an MD5 sum: clears it and sets the four start values of MD5 (RFC 1321). */
#include "game/cps.h"
#include <nitro/mi.h>

void CPSi_md5_init(CpsMd5 *md5) {
    MI_CpuFill8(md5, 0, sizeof(CpsMd5));
    md5->state[0] = 0x67452301;
    md5->state[1] = 0xefcdab89;
    md5->state[2] = 0x98badcfe;
    md5->state[3] = 0x10325476;
}
