#include "../game/ov022_core.h"

/* Appends the sprites of one cell to a list and returns their number. */
int Ov022_AddCellSprites(SpriteManager *manager, Sprite **out, const void *cell, int x, int y,
    int affine) {
    int position[2];
    int free = NNS_G2dGetOamManagerOamCapacity(&manager->oam);
    int count;

    position[0] = FX(x);
    position[1] = FX(y);
    count = NNS_G2dMakeCellToOams(*out, (u16)free, cell, 0, position, (u16)affine, 1);
    *out += count;
    return count;
}
