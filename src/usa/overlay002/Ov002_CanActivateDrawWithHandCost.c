#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf09c[];
extern int Ov002_GetEffectDrawCount(Ov002Effect *self);
extern int Ov002_CanActivateWithListableOtherHandCard(Ov002Effect *effect, int);

int Ov002_CanActivateDrawWithHandCost(Ov002Effect *effect, int context) {
    int p = Ov002_GetEffectDrawCount(effect);
    unsigned int v = *(unsigned int *)(data_ov002_022cf09c + (effect->player & 1) *
            (int)sizeof(Ov002Player));

    if (v < (unsigned int)p) {
        return 0;
    }
    return Ov002_CanActivateWithListableOtherHandCard(effect, context);
}
