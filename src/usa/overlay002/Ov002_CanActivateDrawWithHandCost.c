#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_DeckCount[];
extern int Ov002_GetEffectDrawCount(Ov002Effect *self);
extern int Ov002_CanActivateWithListableOtherHandCard(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateDrawWithHandCost(Ov002Effect *effect, Ov002Effect *context) {
    int p = Ov002_GetEffectDrawCount(effect);
    unsigned int v = *(unsigned int *)(gOv002_Duel_DeckCount + (effect->player & 1) *
            (int)sizeof(Ov002Player));

    if (v < (unsigned int)p) {
        return 0;
    }
    return Ov002_CanActivateWithListableOtherHandCard(effect, context);
}
