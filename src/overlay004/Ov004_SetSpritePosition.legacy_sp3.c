#include "ov004_wifi.h"

/* Moves one entry of a sprite. With UI_WHOLE_SPRITE the first one goes there and the others keep
 * their distance to it. */
void Ov004_SetSpritePosition(UiSprite *sprite, int index, int x, int y) {
    UiOam *entries = sprite->oam;

    if (index >= 0) {
        UiOam_SetPosition(&entries[index], x, y);
    } else {
        int baseX;
        int baseY;
        int i;
        int dx;
        int dy;

        UiOam_GetPosition(&entries[0], (u32 *)&baseX, (u32 *)&baseY);
        UiOam_SetPosition(&entries[0], x, y);
        dx = x - baseX;
        dy = y - baseY;
        for (i = 1; i < sprite->count; i++) {
            int entryX;
            int entryY;

            UiOam_GetPosition(&entries[i], (u32 *)&entryX, (u32 *)&entryY);
            UiOam_SetPosition(&entries[i], entryX + dx, entryY + dy);
        }
    }
}
