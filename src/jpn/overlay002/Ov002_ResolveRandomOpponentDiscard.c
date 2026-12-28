#include "../game/ov002_effect_steps.h"

extern void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);

int Ov002_ResolveRandomOpponentDiscard(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    Ov002_RequestRandomDiscard(1 - effect->player, 1, 1);
    return 0;
}
