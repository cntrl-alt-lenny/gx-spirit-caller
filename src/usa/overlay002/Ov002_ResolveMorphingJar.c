#include "../game/ov002_effect_steps.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"

/* Empties both hands, one card at each call, then each player draws five cards. */
int Ov002_ResolveMorphingJar(Ov002Effect *effect) {
    int player;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        player = effect->player;
        if (DUEL.players[player & 1].handCount == 0) {
            return 0x7f;
        }
        Ov002_DiscardHandCard(player, 0, 0);
        return RESOLVE_BEGIN;
    case 0x7f:
        player = 1 - effect->player;
        if (DUEL.players[player & 1].handCount == 0) {
            return 0x7e;
        }
        Ov002_DiscardHandCard(player, 0, 1);
        return 0x7f;
    case 0x7e:
        Ov002_BeginEventGroup();
        Ov002_QueueEffectDraw(effect->player, 5);
        return 0x7d;
    case 0x7d:
        Ov002_QueueEffectDraw(1 - effect->player, 5);
        Ov002_EndEventGroup();
        return 0x7c;
    }
    return 0;
}
