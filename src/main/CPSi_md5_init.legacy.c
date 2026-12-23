/* CPSi_md5_init: Family G memset + MD5 seed init. */
#include <nitro/mi.h>

void CPSi_md5_init(unsigned int *self) {
    MI_CpuFill8(self, 0, 88);
    self[0] = 0x67452301;
    self[1] = 0xefcdab89;
    self[2] = 0x98badcfe;
    self[3] = 0x10325476;
}
