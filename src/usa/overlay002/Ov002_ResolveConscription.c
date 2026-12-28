#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_CanBeNormalSummoned(int arg);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern int Ov002_QueueMoveCopyDeckToHand(int player, Ov002CardWord *card, int show);
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueSetPlayerFlag(int player, int bit, int enabled);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

/* Show the top card of the opponent's deck. A monster that passes the summon checks is summoned for
 * the player. If there is no zone or no Special Summon is allowed, it is sent to the grave, or
 * removed from play if a rule says so. Any other card goes to the opponent's hand. */
int Ov002_ResolveConscription(Ov002Effect *effect) {
    if (DUEL.players[(1 - effect->player) & 1].deckCount != 0) {
        int id = DUEL.players[(1 - effect->player) & 1].deck[0].id;

        if (Ov002_IsCardVisible(1 - effect->player, DECK, 0) == 0) {
            Ov002_QueueFlipDeckTopDisplay(1 - effect->player);
        }
        Ov002_QueueShowTargetAtDeckTop(1 - effect->player);

        if (Card_IsMonster(id) != 0 && Card_CanBeNormalSummoned(id) != 0 &&
                Ov002_CanSpecialSummonCard(effect->player, id) != 0) {
            if (Ov002_CountFreeMonsterZones(effect->player) != 0 &&
                    Ov002_CanSpecialSummon(effect->player) != 0) {
                Ov002_StartSpecialSummonAskPosition(effect->player,
                        DUEL.players[(1 - effect->player) & 1].deck, 1, 0);
            } else {
                Ov002_SendDeckTopToGrave(1 - effect->player, 1, 1);
            }
        } else {
            Ov002_QueueMoveCopyDeckToHand(1 - effect->player,
                    DUEL.players[(1 - effect->player) & 1].deck, 0);
            Ov002_QueueSetPlayerFlag(1 - effect->player, 2, 1);
        }
    }
    return 0;
}
