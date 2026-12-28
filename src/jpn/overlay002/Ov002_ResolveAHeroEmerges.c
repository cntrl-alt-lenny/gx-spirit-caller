#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern void Ov002_DiscardHandCard(int player, int handIndex, int opposing);
extern void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* The other player picks a card of the hand: a monster that may be summoned is summoned, any other
 * card is discarded. */
int Ov002_ResolveAHeroEmerges(Ov002Effect *effect) {
    int handIndex;
    int cardId;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (!Ov002_CountFreeMonsterZones(effect->player)) {
            return 0;
        }
        if (!Ov002_CanSpecialSummon(effect->player)) {
            return 0;
        }
        if (!DUEL.players[effect->player & 1].handCount) {
            return 0;
        }
        Ov002_RequestChooseOtherHandCard(1 - effect->player, effect->id, 0);
        return 0x7f;
    case 0x7f:
        handIndex = DUEL.replyValues[0];
        cardId = DUEL.players[effect->player & 1].hand[handIndex].id;
        if (Card_IsMonster(cardId) && Ov002_CanSpecialSummonCard(effect->player, cardId)) {
            Ov002_StartSpecialSummonAskPosition(effect->player, &DUEL.players[effect->player & 1].hand[handIndex],
                    1, 0);
        } else {
            Ov002_DiscardHandCard(effect->player, handIndex, 0);
        }
        return 0;
    }
    return 0;
}
