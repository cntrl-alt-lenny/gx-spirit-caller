#include "../game/ov002_effect_steps.h"

extern void Ov002_RequestRandomDiscard(unsigned int player, unsigned int opposingEffect,
        unsigned int count);

int Ov002_ResolveRandomOpponentDiscard(Ov002Effect *effect, int unusedPrevious) {
    Ov002_RequestRandomDiscard(1 - effect->player, 1, 1);
    return 0;
}
