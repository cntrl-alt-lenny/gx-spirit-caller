#include "../game/ov002_effect_steps.h"

extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);

int Ov002_StartOptionalGraveReturnWithMark(Ov002Effect *effect, Ov002Effect *previous) {
    int r = Ov002_StartOptionalActivation(effect, previous);

    if (r < 0) {
        Ov002_AddPlayerEffect(effect->player, effect->id, 1, 0);
    }
    return r;
}
