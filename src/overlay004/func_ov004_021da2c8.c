/* func_ov004_021da2c8: VRAM-bank palette/tile row clearer. idx*0x30 mod 256
 * selects a row (r5); rows <= 0xd0 clear one 0x180-byte block at
 * base+(r5/8)*64. Rows > 0xd0 split into two smaller clears using the
 * complementary distances (0x100-r5) and (0x30-(0x100-r5)) from the two
 * row-boundaries, each scaled *32/8*2 (=*8).
 */
#include <nitro/g2.h>
#include <nitro/mi.h>

void func_ov004_021da2c8(int idx) {
    int r5 = (idx * 0x30) % 256;
    int base;

    if (r5 <= 0xd0) {
        base = G2S_GetBG2ScrPtr();
        MIi_CpuClearFast(0, (char *)base + (r5 / 8) * 64, 0x180);
    } else {
        int r4;
        base = G2S_GetBG2ScrPtr();
        r4 = 0x100 - r5;
        MIi_CpuClearFast(0, (char *)base + (r5 / 8) * 64, ((r4 * 32) / 8) * 2);

        base = G2S_GetBG2ScrPtr();
        MIi_CpuClearFast(0, (char *)base, (((0x30 - r4) * 32) / 8) * 2);
    }
}
