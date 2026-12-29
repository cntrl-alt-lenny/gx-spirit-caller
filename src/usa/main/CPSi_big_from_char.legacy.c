#include "../game/cps_numbers.h"
#include <nitro/mi.h>

void CPSi_big_from_char(unsigned short *out, unsigned char *in, int length, int capacity) {
    MI_CpuFill8(out, 0, capacity * 2);
    in += length - 1;
    while (length > 1) {
        *out++ = in[0] + (in[-1] << 8);
        length -= 2;
        in -= 2;
    }
    if (length > 0) {
        *out = *in;
    }
}
