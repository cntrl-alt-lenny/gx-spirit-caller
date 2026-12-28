#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_effects.h"

enum { PLAYER_STARTED = 3, UNION_LINK = 11 };

extern int Card_IsMonster(int id);
extern int Card_IsUnion(int id);
extern int Card_IsUsableByEitherPlayer(int cardId);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_HasPlayerStartedEffect(u16 id);
extern int Ov002_IsActivationTimingAllowed(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CheckEffectActivation(Ov002Effect *effect, Ov002Effect *other);

/* Can the acting player start the effect of this face-up card? A monster in the back row must be a
 * Union in use as equipment. Pending events are tried one by one until one passes. The
 * last one tried stays in the effect. */
int Ov002_CanUseFaceUpEffect(Ov002Effect *effect, Ov002Effect *previous) {
    u32 i;
    int equipped;
    int actingPlayer = effect->player ^ effect->swapPlayer;

    if (actingPlayer == DUEL_INFO.localPlayer) {
        DUEL.actionBlockReason = 4;
    }
    if (effect->id == 0) {
        return 0;
    }
    effect->category = PLAYER_STARTED;
    if (SLOT(effect->player, effect->slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_HasPlayerStartedEffect(effect->id) == 0) {
        return 0;
    }
    if (effect->swapPlayer) {
        if (Card_IsUsableByEitherPlayer(effect->id) == 0) {
            return 0;
        }
    }
    if (Card_IsMonster(effect->id)) {
        if (effect->slot >= FIRST_BACK_ROW) {
            if (Card_IsUnion(effect->id) == 0) {
                return 0;
            }
            equipped = Ov002_GetEquippedSlot(effect->player, effect->slot);
            if (equipped == NO_LINK) {
                return 0;
            }
            if (Ov002_GetSlotLinkKind((u8)equipped, (u8)(equipped >> 8), effect->player,
                    effect->slot) != UNION_LINK) {
                return 0;
            }
        }
    } else {
        if (effect->slot < FIRST_BACK_ROW) {
            return 0;
        }
    }
    if (EFFECTS.eventCount == 0) {
        if (Ov002_IsActivationTimingAllowed(effect, previous) &&
                Ov002_CheckEffectActivation(effect, previous)) {
            return 1;
        }
    } else {
        for (i = 0; i < EFFECTS.eventCount; i++) {
            effect->event = EFFECTS.events[i];
            effect->value = EFFECTS.details[i];
            if (Ov002_IsActivationTimingAllowed(effect, previous) &&
                    Ov002_CheckEffectActivation(effect, previous)) {
                return 1;
            }
        }
    }
    return 0;
}
