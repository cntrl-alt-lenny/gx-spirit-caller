/* CPSi_sha1_init: Family G memset + SHA-1 seed init. */
#include <nitro/mi.h>

void CPSi_sha1_init(unsigned int *self) {
    MI_CpuFill8(self, 0, 92);
    self[0] = 0x67452301;
    self[1] = 0xefcdab89;
    self[2] = 0x98badcfe;
    self[3] = 0x10325476;
    self[4] = 0xc3d2e1f0;
}
