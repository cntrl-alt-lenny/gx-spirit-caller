#include "../game/ov002_effect.h"
#include "../game/ov002_ai.h"

extern void Ov002_ComputeEffectLifePointChanges(Ov002Effect *self, int *out);

int Ov002_AiWouldLinkLowerOwnLife(Ov002Effect *effect, Ov002Effect *previous) {
    int lifeChange[2];
    int player;

    if (previous == 0) {
        return 0;
    }
    Ov002_ComputeEffectLifePointChanges(previous, lifeChange);
    player = effect->player;
    return lifeChange[player] < 0;
}
