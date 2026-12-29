/* Adds a label to the sprites, 32 by 8 pixels each; draws its text first when that has changed. */
#include "../game/sprite_cell.h"
#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_UpdateLabel(Label *label) {
    int width, height;
    int tileShift;
    u32 tiles;
    int mappingShift;
    int row, column;
    Sprite *sprite;

    if (label->changed) {
        Ov000_DrawLabel(label);
    }
    if (!label->shown) {
        return;
    }
    mappingShift = Layer_GetMappingOfEngine(label->engine);
    tileShift = mappingShift + 5;
    tiles = label->tiles;
    Ov000_GetLabelSize(label, &width, &height);
    for (row = 0; row < height; row++) {
        for (column = 0; column < (width >> 2); column++) {
            sprite = (Sprite *)SpriteList_Add(label->engine, label->order);
            MIi_CpuClear16(0, sprite, sizeof(Sprite));
            sprite->x = (label->position.x >> 12) + column * 32;
            sprite->y = (label->position.y >> 12) + row * 8;
            sprite->colours256 = 0;
            sprite->attr01 |= ATTR01_32X8;
            sprite->palette = label->palette;
            sprite->tile = (tiles >> tileShift) + ((width * row + column * 4) >> mappingShift);
            sprite->mode = label->blend;
        }
    }
}
