#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_chain.h"

extern int Card_IsArchfiend(int id);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);

int Ov002_RecheckFallingDown(void) {
    int side;
    int pass;
    int slot;
    int otherSlot;
    int archfiends;

    for (pass = 0; pass < 2; pass++) {
        side = DUEL.turnPlayer ^ pass;
        for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
            unsigned flags;
            if (SLOT(side, slot).card.id != FALLING_DOWN) {
                continue;
            }
            if (SLOT(side, slot).faceUp == 0) {
                continue;
            }
            flags = SLOT(side, slot).flags;
            if ((flags >> 6) & 1) {
                continue;
            }
            if (((flags >> 1) | (flags >> 2)) & 1) {
                if (EFFECTS.current == 0) {
                    continue;
                }
            }
            archfiends = 0;
            for (otherSlot = 0; otherSlot <= FIELD_SLOT; otherSlot++) {
                if (SLOT(side, otherSlot).faceUp != 0) {
                    unsigned otherFlags = SLOT(side, otherSlot).flags;
                    if (!(((otherFlags >> 1) | (otherFlags >> 2)) & 1)) {
                        if (Card_IsArchfiend(SLOT(side, otherSlot).card.id) != 0) {
                            archfiends++;
                        }
                    }
                }
            }
            if (archfiends == 0) {
                Ov002_DestroySlotByCardId(side, slot, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
