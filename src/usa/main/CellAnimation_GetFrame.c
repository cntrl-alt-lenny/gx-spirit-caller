#include "../game/sprite_list.h"

extern u32 NNS_G2dGetAnimCtrlCurrentFrame(AnimationControl *control);

u32 CellAnimation_GetFrame(CellAnimation *sprite) {
    return NNS_G2dGetAnimCtrlCurrentFrame(&sprite->control);
}
