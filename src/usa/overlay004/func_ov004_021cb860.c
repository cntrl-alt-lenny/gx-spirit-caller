/* func_ov004_021cb860: VRAM-bank-style copy dispatcher. Splits `index`
 * into a row (index*0x30/0x100) and, when the row exceeds 0xd0, into two
 * further sub-copies covering the wrap-around remainder. */
#include <nitro/g2.h>
#include <nitro/mi.h>

void func_ov004_021cb860(int index) {
    int t = index * 0x30;
    int v = t % 0x100;
    int base;

    if (v > 0xd0)
        goto wrap;

    base = G2S_GetBG2ScrPtr();
    MIi_CpuClearFast(0, base + (v / 8) * 64, 0x180);
    return;

wrap:
    {
        int w;
        base = G2S_GetBG2ScrPtr();
        w = 0x100 - v;
        MIi_CpuClearFast(0, base + (v / 8) * 64, (w * 32 / 8) * 2);
        base = G2S_GetBG2ScrPtr();
        MIi_CpuClearFast(0, base, ((0x30 - w) * 32 / 8) * 2);
    }
}
