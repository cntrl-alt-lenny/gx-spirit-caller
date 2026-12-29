#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_resolve.h"
#include "../game/ov002_resolve_moves.h"
#include "../game/ov002_resolve_summon.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

/* Ov002_IsSummonTypeAndAttributeAllowed  whether the player may summon the card */

extern unsigned int Card_GetType(int id);

/* In category OFF_FIELD_TRIGGER: summons the first card in the hand with the source's name, which
 * need not be the source, and records effect->value for the player. Otherwise effect->value is a
 * card id, and its type picks the effect to resolve. */
int Ov002_ResolveSummonOrBranchByStoredType(Ov002Effect *effect, Ov002Effect *previous) {
    int handIndex;

    if (effect->category == OFF_FIELD_TRIGGER) {
        handIndex = Ov002_FindInHandByName(effect->player, effect->id);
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
        Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, (unsigned short)effect->value);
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
