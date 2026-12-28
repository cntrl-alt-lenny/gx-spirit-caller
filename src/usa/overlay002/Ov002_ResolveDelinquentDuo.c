#include "../game/ov002_effect_steps.h"

extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);

/* The chosen player discards one card at random, then one of their own choice. */
int Ov002_ResolveDelinquentDuo(Ov002Effect *effect) {
    int player = effect->targets[0] & 1;

    if (effect->effectNegated) {
        return 0;
    }

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (DUEL.players[player & 1].handCount == 0) {
            return 0;
        }
        Ov002_BeginEventGroup();
        Ov002_RequestRandomDiscard(player, 1, 1);
        return 0x7f;
    case 0x7f:
        Ov002_RequestDiscard(player, 1, 0, 1);
        return 0x7e;
    case 0x7e:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
