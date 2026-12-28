#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInHandById(int player, int cardId);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern void Ov002_QueueAddSlotEffectForCopy(int copy, int effect, int kindAndParameter, u16 value);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* Special Summons the first card of this name in the hand, and records targets[0] in an effect of
 * effect->copy, which may be another copy than the one summoned. */
int Ov002_ResolveSummonByHandIdAndMarkCopy(Ov002Effect *effect, Ov002Effect *context) {
    int handIndex = Ov002_FindInHandById(effect->player, effect->id);

    if (handIndex < 0) {
        return 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, effect->id) == 0) {
        return 0;
    }
    Ov002_QueueAddSlotEffectForCopy(effect->copy, effect->id, 1, effect->targets[0]);
    {
        int player = effect->player;
        Ov002_StartSpecialSummonAskPosition(player, &DUEL.players[player & 1].hand[handIndex], 1,
                (u32)effect->id << 16);
    }
    return 0;
}
