#include "../game/ov003_core.h"

void Ov003_AddSprite(Janken *janken, int engine, CellAnimation *sprite, int frame, int x, int y,
    int order, int priority, int pictureOffset, int paletteOffset) {
    int position[2];

    position[0] = FX(x);
    position[1] = FX(y);
    if (frame != -1) {
        func_0201e7ac(sprite, frame);
    }
    func_0201e910(engine, sprite->cell, position, 0, 0, 0, order, priority, pictureOffset,
        paletteOffset, 0, 0);
    if (frame == -1) {
        func_0201e798(sprite, 1);
        NNS_G2dTickCellAnimation(sprite, ONE_FRAME);
    }
}
