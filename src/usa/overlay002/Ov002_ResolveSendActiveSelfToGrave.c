#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_resolve_moves.h"

/* Asks to send the card to the graveyard, if it is still in its slot and face up. The move can
 * still turn into a removal from play. */
int Ov002_ResolveSendActiveSelfToGrave(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    char *slots = (char *)&DUEL + PLAYER_OFFSET(effect->player) + 0x30;
    Ov002CardWord *card = (Ov002CardWord *)(slots + SLOT_OFFSET(effect->slot));

    if (effect->copy != COPY_AT(card)) {
        return 0;
    }
    if (ACTIVE(PLAYER_OFFSET(effect->player), effect->slot) == 0) {
        return 0;
    }
    Ov002_SendSlotToGraveBySourceCardId(effect->player, effect->slot, 0, 0);
    return 0;
}
