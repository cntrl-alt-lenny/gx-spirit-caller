#include "ov005_core.h"
#include <nitro/mi.h>

void func_ov005_021abc88(int *o, int idx) {
    int w = *(unsigned short *)((char *)o + 20);
    if (w == 0 || *(unsigned short *)((char *)o + 22) == 0) return;
    if ((o + idx)[6] == 0) return;
    MIi_CpuClearFast(0, (o + idx)[6], w * *(unsigned short *)((char *)o + 22) * 32);
}
