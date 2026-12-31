#include "../game/ov002_effect.h"
#include "../game/ov002_choose_targets.h"

int Ov002_ChoosePitchBlackPowerStone(Ov002Effect *p, Ov002Effect *x) {
    if (p->targets[2] == 0) {
        return 1;
    }
    return Ov002_ChooseFieldTarget(p, x);
}
