#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_FindInHandById(int player, int cardId);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId); /* whether the player may summon the card */
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_ResolveDestroyTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_ResolveReviveGraveTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* In category OFF_FIELD_TRIGGER: summons the first card in the hand with the source's name, which
 * need not be the source, and records effect->value for the player. Otherwise effect->value is a
 * card id, and its type picks the effect to resolve. */
int Ov002_ResolveSummonOrBranchByStoredType(Ov002Effect *effect, Ov002Effect *previous) {
    int handIndex;

    if (effect->category == OFF_FIELD_TRIGGER) {
        handIndex = Ov002_FindInHandById(effect->player, effect->id);
        if (handIndex < 0) {
            return 0;
        }
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
            return 0;
        }
        if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, effect->id) == 0) {
            return 0;
        }
        Ov002_StartSpecialSummonAskPosition(effect->player, &DUEL.players[effect->player & 1].hand[handIndex], 1,
                effect->id << 16);
        Ov002_AddPlayerEffect(effect->player, effect->id, 1, (unsigned short)effect->value);
        return 0;
    }
    if (Card_GetType(effect->value) == CARD_TYPE_SPELL) {
        return Ov002_ResolveLifePointChanges(effect, previous);
    }
    if (Card_GetType(effect->value) == CARD_TYPE_TRAP) {
        return Ov002_ResolveDestroyTarget(effect, previous);
    }
    return Ov002_ResolveReviveGraveTarget(effect, previous);
}
