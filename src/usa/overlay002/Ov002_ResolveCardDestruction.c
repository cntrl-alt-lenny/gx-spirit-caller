#include "../game/ov002_effect_steps.h"

extern void Ov002_DiscardHandCard(int player, int handIndex, int opposing);
extern int Ov002_DrawCards(int player, int count);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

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
        Ov002_DrawCards(DUEL.turnPlayer, effect->targets[DUEL.turnPlayer]);
        return 0x7e;
    case 0x7e:
        player = 1 - DUEL.turnPlayer;
        Ov002_DrawCards(player, effect->targets[player]);
        Ov002_EndEventGroup();
        return 0x7d;
    }
    return 0;
}
