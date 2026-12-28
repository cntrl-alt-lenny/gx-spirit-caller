#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_GetSlotCounterLimit(int id);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Card_IsMonster(int id);

/* The slot's counter, or -1 when the card has no counter, has reached its limit, lacks the link or
 * effect it counts for, or is in the wrong row. Cocoon of Evolution counts from the back row. */
int Ov002_GetSlotCounterBelowLimit(int player, int slot) {
    int id = Ov002_GetSlotCardId(player, slot);
    int limit = Card_GetSlotCounterLimit(id);

    if (limit != 0) {
        switch (id) {
        case COCOON_OF_EVOLUTION: {
            int equipped = Ov002_GetEquippedSlot(player, slot);

            if (equipped == NO_LINK) {
                return -1;
            }
            if (Ov002_GetSlotCardId((u8)equipped, (u8)((u16)equipped >> 8)) != PETIT_MOTH) {
                return -1;
            }
            break;
        }
        case VISER_DES:
            if (Ov002_GetEquippedSlot(player, slot) == NO_LINK) {
                return -1;
            }
            break;
        case FUTURE_FUSION:
            if (Ov002_SlotHasEffectKind(player, slot, id, 1) == 0) {
                return -1;
            }
            break;
        }
        if (limit <= (u16)SLOT(player, slot).counter) {
            return -1;
        }
        if (Card_IsMonster(id) == 0 || id == COCOON_OF_EVOLUTION) {
            if (slot < FIRST_BACK_ROW) {
                return -1;
            }
        } else {
            if (slot >= MONSTER_SLOTS) {
                return -1;
            }
        }
        return (u16)SLOT(player, slot).counter;
    }
    return -1;
}
