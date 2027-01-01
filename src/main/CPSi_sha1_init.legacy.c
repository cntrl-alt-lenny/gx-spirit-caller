/* Starts a SHA-1 sum: clears it and sets the five start values of SHA-1 (RFC 3174). */
#include "game/cps.h"
#include <nitro/mi.h>

void CPSi_sha1_init(CpsSha1 *sha1) {
    MI_CpuFill8(sha1, 0, sizeof(CpsSha1));
    sha1->state[0] = 0x67452301;
    sha1->state[1] = 0xefcdab89;
    sha1->state[2] = 0x98badcfe;
    sha1->state[3] = 0x10325476;
    sha1->state[4] = 0xc3d2e1f0;
}
