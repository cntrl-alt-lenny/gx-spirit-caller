#include "../game/ov002_effect_steps.h"

extern void Ov002_DiscardHandCard(int player, int handIndex, int opposing);
extern int Ov002_DrawCards(int player, int count);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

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
        Ov002_DrawCards(effect->player, 5);
        return 0x7d;
    case 0x7d:
        Ov002_DrawCards(1 - effect->player, 5);
        Ov002_EndEventGroup();
        return 0x7c;
    }
    return 0;
}
