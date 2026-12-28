#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_chain.h"

extern int Ov002_GetSlotSpellCounterCount(int player, int slot);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);

/* Tries to destroy the first face-up Pitch-Black Power Stone without counters that passes the flag
 * checks, the turn player's first. Returns 1 if it tried, whether or not the card went. */
int Ov002_RecheckPitchBlackPowerStone(void) {
    int player, slot, pass;

    for (pass = 0; pass < 2; pass++) {
        Ov002Slot *card;
        char *cursor, *base;
        player = TURN.turnPlayer ^ pass;
        base = ROW_BYTES(player);
        card = &((Ov002Player *)base)->slots[FIRST_BACK_ROW];
        cursor = base + SLOT_OFFSET(FIRST_BACK_ROW);
        for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT;
                slot++, card++, cursor += sizeof(Ov002Slot)) {
            if (card->card.id == PITCH_BLACK_POWER_STONE && CURSOR_SLOT(cursor).faceUp != 0) {
                u32 flags = CURSOR_SLOT(cursor).flags;
                if (((flags >> 6) & 1) == 0 &&
                        ((((flags >> 1) | (flags >> 2)) & 1) == 0 || EFFECTS.current != 0)) {
                    if (Ov002_GetSlotSpellCounterCount(player, slot) == 0) {
                        Ov002_DestroySlotByCardId(player, slot, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
