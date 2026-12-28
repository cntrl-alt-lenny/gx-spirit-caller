#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInHand(int player, u32 copy);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern int Ov002_CanSpecialSummon(int player);

int Ov002_ResolveSummonSelfFromHand(Ov002Effect *effect) {
    int handIndex = Ov002_FindInHand(effect->player, effect->copy);

    if (handIndex < 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, effect->id) == 0) {
        return 0;
    }
    Ov002_StartSpecialSummonAskPosition(effect->player, &DUEL.players[effect->player & 1].hand[handIndex], 1,
            effect->id << 16);
    return 0;
}
