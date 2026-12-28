#include "../game/ov002_field.h"
#include "game/card_ids.h"

extern int Card_HasSameName(int first, int second);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

/* Whether an active Prohibition names this card: its counter holds the id. Copies recorded on it are
 * exempt; copy -1 asks about the card in general. */
int Ov002_IsCardProhibited(int cardId, int copy) {
    int player;
    int slot;

    if ((copy >> 1) == 0) {
        return 0;
    }
    for (player = 0; player < 2; player++) {
        for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
            if (SLOT(player, slot).card.id == PROHIBITION) {
                u32 flags = SLOT(player, slot).flags;
                u32 faceUp = SLOT(player, slot).faceUp;

                if (EFFECT_ACTIVE(faceUp, flags)) {
                    if (Card_HasSameName(cardId, SLOT(player, slot).counter)) {
                        if (copy < 0) {
                            return 1;
                        }
                        if (Ov002_SlotHasEffectValue(player, slot, PROHIBITION, copy) == 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
