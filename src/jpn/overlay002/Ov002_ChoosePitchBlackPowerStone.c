#include "../game/ov002_effect.h"
extern int Ov002_ChooseFieldTarget(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ChoosePitchBlackPowerStone(Ov002Effect *p, Ov002Effect *x) {
    if (p->targets[2] == 0) return 1;
    return Ov002_ChooseFieldTarget(p, x);
}
