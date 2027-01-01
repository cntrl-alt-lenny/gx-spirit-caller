#include "ov004_wifi.h"

/* Copies a part of a map 32 tiles wide to the top of the screen's. */
void Ov004_CopyToMap(const u16 *src, int x, int width, int rows) {
    u8 *dst = gOv004_Map->map + x * 2;
    int i;

    for (i = 0; i < rows; i++) {
        MIi_CpuCopy16(src, dst, width * 2);
        src += SCREEN_MAP_ROW / sizeof(u16);
        dst += SCREEN_MAP_ROW;
    }
}
