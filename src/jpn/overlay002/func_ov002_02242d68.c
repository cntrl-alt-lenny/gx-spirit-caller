#include "../game/ov002_effect_steps.h"

extern int Ov002_ChooseFieldTarget(Ov002Effect *effect, int previous);

int func_ov002_02242d68(Ov002Effect *effect, int previous) {
    if (effect->category == 1 && effect->event == 5) {
        return 1;
    }
    switch (effect->id) {
    case 0x1503:
    case TSUKUYOMI:
        return Ov002_ChooseFieldTarget(effect, previous);
    default:
        return 1;
    }
}
