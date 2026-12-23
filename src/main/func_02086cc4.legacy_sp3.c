#include <nitro/fx_div.h>

void func_02086cc4(int *dest, char *obj) {
    int f2c12 = *(unsigned short *)(obj + 0x2c) << 12;
    int f2e12 = *(unsigned short *)(obj + 0x2e) << 12;
    int r;

    FX_DivAsync(f2e12, f2c12);

    dest[0] = *(short *)(obj + 0x22);
    dest[5] = *(short *)(obj + 0x22);

    r = FX_GetDivResult();
    dest[1] = (*(short *)(obj + 0x20) * r) >> 12;

    FX_DivAsync(f2c12, f2e12);

    dest[0xc] = (*(unsigned short *)(obj + 0x2c) * *(short *)(obj + 0x20)) << 4;
    dest[0xd] = ((-(int)*(unsigned short *)(obj + 0x2e)) * (*(short *)(obj + 0x22) - 0x1000)) << 4;

    r = FX_GetDivResult();
    dest[4] = ((-(int)*(short *)(obj + 0x20)) * r) >> 12;
}
