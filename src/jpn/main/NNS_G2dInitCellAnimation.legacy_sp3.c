#include "../game/scene2d.h"
#include "../game/library_objects.h"

extern void NNSi_G2dSrtcInitControl(G2dSrtControl *control, int type);
extern void NNS_G2dSetCellAnimationSequence(void *animation, const void *sequence);

void NNS_G2dInitCellAnimation(CellAnimation *animation, const void *sequence, CellBank *cellBank) {
    animation->cellBank = cellBank;
    animation->transferHandle = -1;
    NNSi_G2dSrtcInitControl((G2dSrtControl *)&animation->transform, 1);
    NNS_G2dInitAnimCtrl(&animation->control);
    NNS_G2dSetCellAnimationSequence(animation, sequence);
}
