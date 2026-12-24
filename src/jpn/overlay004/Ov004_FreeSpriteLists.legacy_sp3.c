#include "ov004_wifi.h"

void Ov004_FreeSpriteLists(void) {
    int i;

    for (i = 0; i < 2; i++) {
        Ov004_FreeList(gOv004_Sprites[i].list);
        Ov004_FreePool(gOv004_Sprites[i].pool);
    }
    Ov004_FreeAndClear(&gOv004_Sprites);
}
