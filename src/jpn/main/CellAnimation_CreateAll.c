#include "../game/sprite_list.h"
#include <nnsys/g2d.h>

extern CellAnimation *CellAnimation_Alloc(int count);

void CellAnimation_CreateAll(AnimationBank *animations, CellBank *cells, CellAnimation **sprites) {
    int i;

    for (i = 0; i < animations->count; i++) {
        sprites[i] = CellAnimation_Alloc(1);
        NNS_G2dInitCellAnimation(sprites[i],
            NNS_G2dGetAnimSequenceByIdx(animations, (u16)i), cells);
    }
}
