#include "../game/ov002_field.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanIncreaseSlotCounter(int player, int slot);

/* Counts the player's active copies of a Spell or Trap that can still take a counter. */
int Ov002_CountSpellTrapsBelowCounterLimit(int player, int cardId) {
    int slot;
    int count = 0;

    for (slot = FIRST_BACK_ROW; slot <= FIELD_SLOT; slot++) {
        int slotCardId = Ov002_GetSlotCardId(player, slot);

        if (slotCardId > 0 && slotCardId == cardId) {
            u32 flags = SLOT(player, slot).flags;
            u16 faceUp = SLOT(player, slot).faceUp;

            if (EFFECT_ACTIVE(faceUp, flags) != 0) {
                if (Ov002_CanIncreaseSlotCounter(player, slot) != 0) {
                    count++;
                }
            }
        }
    }
    return count;
}
