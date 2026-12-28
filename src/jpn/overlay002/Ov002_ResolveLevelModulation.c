#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_PassesRevivalMarkCheck(Ov002CardWord *card); /* 0 if Special-Summon-only and not marked */
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_DrawCards(int player, int count);
/* Special Summons a card. The player chooses the position. */
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

/* The opponent draws two cards. Then the chosen monster is summoned from the Graveyard if it is
 * still there and the player can summon it. */
int Ov002_ResolveLevelModulation(Ov002Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;
    int graveIndex;
    Ov002CardWord *card;

    Ov002_DrawCards(1 - effect->player, 2);
    if (!Ov002_CountFreeMonsterZones(player)) {
        return 0;
    }
    if (!Ov002_CanSpecialSummon(player)) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        graveIndex = Ov002_FindInGrave(player, Ov002_GetTargetCopy(effect, 0));
        if (graveIndex >= 0) {
            card = &DUEL.players[player & 1].grave[graveIndex];
            if (!Ov002_PassesRevivalMarkCheck(card)) {
                return 0;
            }
            Ov002_StartSpecialSummonAskPosition(player, card, 1, effect->id << 16);
        }
    }
    return 0;
}
