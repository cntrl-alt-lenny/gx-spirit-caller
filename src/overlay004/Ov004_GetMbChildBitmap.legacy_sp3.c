#include "ov004_wifi.h"

extern u16 *gOv004_MbBitmaps[];

u16 Ov004_GetMbChildBitmap(int index) {
    u16 *base = (u16 *)gOv004_MbWork;

    gOv004_MbBitmaps[0] = base + 1;
    gOv004_MbBitmaps[1] = base + 2;
    gOv004_MbBitmaps[2] = base + 3;
    gOv004_MbBitmaps[3] = base + 4;
    gOv004_MbBitmaps[4] = base + 5;
    gOv004_MbBitmaps[5] = base + 6;
    return *gOv004_MbBitmaps[index];
}
