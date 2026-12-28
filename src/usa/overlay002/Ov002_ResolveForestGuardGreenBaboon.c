#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_FindInHand(int player, u32 copy);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* Special Summons this card if it is found: in the grave if its slot is GRAVE, else the hand. */
int Ov002_ResolveForestGuardGreenBaboon(Ov002Effect *effect, Ov002Effect *context) {
    int index;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, effect->id) == 0) {
        return 0;
    }
    if (effect->slot == GRAVE) {
        index = Ov002_FindInGrave(effect->player, effect->copy);
        if (index >= 0) {
            Ov002_StartSpecialSummonAskPosition(effect->player, &DUEL.players[effect->player & 1].grave[index], 1,
                    effect->id << 16);
        }
    } else {
        index = Ov002_FindInHand(effect->player, effect->copy);
        if (index >= 0) {
            Ov002_StartSpecialSummonAskPosition(effect->player, &DUEL.players[effect->player & 1].hand[index], 1,
                    effect->id << 16);
        }
    }
    return 0;
}
