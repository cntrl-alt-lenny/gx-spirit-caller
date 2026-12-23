#include <nitro/g2.h>
#include <nitro/mi.h>

int func_ov006_021ca464(char *self) {
    int x, y;
    MIi_CpuClearFast(0, G2S_GetBG1ScrPtr(), 0x800);
    for (y = 0; y < *(int *)(self + 0x5c); y++) {
        for (x = 0; x < *(int *)(self + 0x58); x++) {
            int tile;
            if (y == 0) {
                tile = x == 0 ? 0 : (x == *(int *)(self + 0x58) - 1 ? 2 : 1);
            } else if (y == *(int *)(self + 0x5c) - 1) {
                if (x == 0) tile = 6;
                else if (x == *(int *)(self + 0x58) - 1) tile = 8;
                else tile = 7;
            } else {
                if (x == 0) tile = 3;
                else if (x == *(int *)(self + 0x58) - 1) tile = 5;
                else tile = 4;
            }
            ((unsigned short (*)[32])G2S_GetBG1ScrPtr())[y][x] =
                (*(int *)(self + 0x38) + tile) | (*(int *)(self + 0x3c) << 12);
        }
    }
    return 1;
}








