#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveApplyTurnPlayerEffect(Ov002Effect *effect) {
    Ov002_AddPlayerEffect(TURN.turnPlayer, effect->id, 1, 0);
    return 0;
}
