#include "../game/ov004_core.h"

void *Ov004_DrawAnimation(SpriteSheet *sheet, int engine, int x, int y, int priority, int index) {
    int position[2];

    position[0] = FX(x);
    position[1] = FX(y);
    return SpriteList_AddAnimation(engine, sheet->sprites[index], position, 0, 0, 0, priority + 8, priority,
                         sheet->pictureOffset, sheet->paletteSlot * EXTENDED_PALETTE_SIZE, 0, 0);
}
