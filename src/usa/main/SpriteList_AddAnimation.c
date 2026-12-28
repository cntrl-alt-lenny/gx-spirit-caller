#include "../game/sprite_list.h"
#include <nitro/mi.h>

extern short *NNS_G2dGetAnimCtrlCurrentElement(CellAnimation *anim);
struct G2dSrtControl;
extern void NNSi_G2dSrtcInitControl(struct G2dSrtControl *control, int type);

static inline int getPaletteOffset(int palette) {
    if (palette >= 0x200) {
        return palette >> 9;
    }
    return palette >> 5;
}

Sprite *SpriteList_AddAnimation(int engine, CellAnimation *anim, int *position, u16 affineIndex,
    int doubleSize, void *matrix, int order, int priority, int pictureOffset, int palette,
    int mode, int mosaic) {
    Sprite *sprites = gSpriteListOamBuffer;
    int shift;
    int tileOffset;
    SpriteCell *cell;
    Sprite *result;
    int x;
    int paletteOffset;
    int count, type;
    short *element;
    int i;
    int y;

    cell = anim->currentCell;
    shift = Layer_GetSpriteMapping(Layer_GetSpriteLayer(engine)) + 5;
    /* The pointer conversion keeps the original order of offset loads. */
    tileOffset = (int)(void *)pictureOffset;
    y = 0;
    x = 0;
    paletteOffset = getPaletteOffset(palette);
    count = NNS_G2dMakeCellToOams(sprites, 32, cell, matrix, position,
        affineIndex, doubleSize);

    type = anim->control.sequence->type & 0xff;
    element = NNS_G2dGetAnimCtrlCurrentElement(anim);
    /* From transform on the cell animation is its SRT control. */
    NNSi_G2dSrtcInitControl((struct G2dSrtControl *)&anim->transform, 1);
    if (type != 0) {
        if (type == 2) {
            x = element[2];
            y = element[3];
        } else {
            x = element[6];
            y = element[7];
        }
    }

    for (i = 0; i < count; i++) {
        int index = count - i - 1;
        CellPart *source = &cell->parts[(u16)index];
        CellPart part;
        short offset;
        int screenY;

        part.attr0 = source->attr0;
        part.attr1 = source->attr1;
        part.attr2 = source->attr2;
        offset = *(u32 *)&part & 0xff;
        if (offset > 127) {
            offset |= 0xff00;
        }
        screenY = (position[1] + (offset << 12) + 0x800) >> 12;
        if (screenY > -64 && screenY < 192) {
            result = SpriteList_Add(engine, order);
            MIi_CpuCopy16(&sprites[index], result, sizeof(CellPart));
            result->tile += tileOffset >> shift;
            result->palette += paletteOffset;
            result->x += x;
            result->y += y;
            result->priority = priority;
            result->mosaic = mosaic;
            result->mode = mode;
        }
    }
    return result;
}
