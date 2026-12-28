#include "../game/ov002_turn.h"

extern int Card_IsMonster(int id);
extern int Ov002_GetSlotCardId(int player, int slot);

/* The lowest serial among the active copies of a card now on the player's side, or 0. A monster
 * that is being taken off the field does not count. */
int Ov002_GetLowestActiveSerialOf(int player, int cardId) {
    int slot;
    int lowest = 0;

    if (Card_IsMonster(cardId)) {
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            int slotCardId = Ov002_GetSlotCardId(player, slot);

            if (slotCardId == cardId) {
                u32 flags = SLOT(player, slot).flags;
                u16 faceUp = SLOT(player, slot).faceUp;

                if (EFFECT_ACTIVE(faceUp, flags)) {
                    if ((TURN.leavingSlots & (1 << (slot + (player << 4)))) == 0) {
                        if (lowest == 0 || lowest > SLOT(player, slot).serial) {
                            lowest = SLOT(player, slot).serial;
                        }
                    }
                }
            }
        }
    } else {
        for (slot = FIRST_BACK_ROW; slot <= FIELD_SLOT; slot++) {
            int slotCardId = Ov002_GetSlotCardId(player, slot);

            if (slotCardId == cardId) {
                u32 flags = SLOT(player, slot).flags;
                u16 faceUp = SLOT(player, slot).faceUp;

                if (EFFECT_ACTIVE(faceUp, flags)) {
                    if (lowest == 0 || lowest > SLOT(player, slot).serial) {
                        lowest = SLOT(player, slot).serial;
                    }
                }
            }
        }
    }
    return lowest;
}
