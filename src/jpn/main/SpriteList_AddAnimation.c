/* SpriteList_AddAnimation: draw one frame of an animated cell: build its sprites in the shared buffer, then
 * copy those that touch the screen to the sprite list of `slot`. Returns the last one written.
 * `tiles` is where the cell's tiles start in sprite memory.
 *
 * `sprites` has to be a variable: the original has no register left for the address in the loop and
 * loads it again at each use, which it does not do for the bare name. */
#include "game/types.h"
#include <nitro/mi.h>

typedef struct {
    u32 y : 8;
    u32 affine : 2;
    u32 mode : 2;
    u32 mosaic : 1;
    u32 : 3;
    u32 x : 9;
    u32 : 7;
    u32 tile : 10;
    u32 priority : 2;
    u32 palette : 4;
    u32 : 16;
} Sprite;

typedef struct {
    u16 attr0, attr1, attr2;
} CellPart;

typedef struct {
    u16 count, flags;
    CellPart *parts;
} Cell;

typedef struct {
    u16 frameCount, loopStart;
    u32 type;
} AnimSequence;

typedef struct {
    char pad0[0x18];
    AnimSequence *sequence;
    char pad1c[0x10];
    Cell *cell;
    char pad30[8];
    int transform;
} CellAnim;

extern Sprite data_02191d58[];

extern Sprite *SpriteList_Add(int screen, int slot);
extern int Layer_GetSpriteMapping(int engine);
extern int Layer_GetSpriteLayer(int screen);
extern short *NNS_G2dGetAnimCtrlCurrentElement(CellAnim *anim);
extern void NNSi_G2dSrtcInitControl(int *transform, int type);
extern int NNS_G2dMakeCellToOams(Sprite *out, u32 count, Cell *cell, void *matrix, int *position,
                                 int affineIndex, int doubleSize);

static inline int getPaletteOffset(int palette) {
    if (palette >= 0x200) return palette >> 9;
    return palette >> 5;
}

Sprite *SpriteList_AddAnimation(int screen, CellAnim *anim, int *position, int affineIndex, int doubleSize,
                      void *matrix, int slot, int priority, void *tiles, int palette, int mode,
                      int mosaic) {
    Sprite *sprites = data_02191d58;
    int shift;
    int tileOffset;
    Cell *cell;
    Sprite *result;
    int x;
    int paletteOffset;
    int count, type;
    short *element;
    int i;
    int y;

    cell = anim->cell;
    shift = Layer_GetSpriteMapping(Layer_GetSpriteLayer(screen)) + 5;
    tileOffset = (int)tiles;
    y = 0;
    x = 0;
    paletteOffset = getPaletteOffset(palette);
    count = NNS_G2dMakeCellToOams(sprites, 32, cell, matrix, position, affineIndex, doubleSize);

    type = anim->sequence->type & 0xff;
    element = NNS_G2dGetAnimCtrlCurrentElement(anim);
    NNSi_G2dSrtcInitControl(&anim->transform, 1);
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
        if (offset > 127) offset |= 0xff00;
        screenY = (position[1] + (offset << 12) + 0x800) >> 12;
        if (screenY > -64 && screenY < 192) {
            result = SpriteList_Add(screen, slot);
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
