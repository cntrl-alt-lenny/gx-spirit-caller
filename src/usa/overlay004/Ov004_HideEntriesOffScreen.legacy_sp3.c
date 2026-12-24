#include "ov004_wifi.h"

void Ov004_HideEntriesOffScreen(void *obj, int top) {
    int x;
    int y;
    int count;
    int i;
    int attr;

    count = Ov004_GetSpriteEntryCount(obj);
    for (i = 0; i < count; i++) {
        Ov004_GetSpritePosition(obj, i, &x, &y);
        if (y >= top && y < 0xc0) {
            attr = 0;
        } else {
            attr = 0x200;
        }
        Ov004_SetSpriteEffect(obj, i, attr, 0);
    }
}
