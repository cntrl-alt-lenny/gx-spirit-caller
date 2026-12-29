#include "../game/ov002_effect_steps.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"

/* targets[player] keeps how many cards each player discards, and so draws. */
int Ov002_ResolveCardDestruction(Ov002Effect *effect) {
    int i, j, player;
    int step;

    if (effect->effectNegated) {
        return 0;
    }
    switch (step = EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        for (i = 0; i < 2; i++) {
            player = DUEL.turnPlayer ^ i;
            effect->targets[player] = DUEL.players[player & 1].handCount;
            for (j = DUEL.players[player & 1].handCount - 1; j >= 0; j--) {
                Ov002_DiscardHandCard(player, j, effect->player != player ? 1 : 0);
            }
        }
        return 0x7f;
    case 0x7f:
        Ov002_BeginEventGroup();
        Ov002_QueueEffectDraw(DUEL.turnPlayer, effect->targets[DUEL.turnPlayer]);
        return 0x7e;
    case 0x7e:
        player = 1 - DUEL.turnPlayer;
        Ov002_QueueEffectDraw(player, effect->targets[player]);
        Ov002_EndEventGroup();
        return 0x7d;
    }
    return 0;
}
