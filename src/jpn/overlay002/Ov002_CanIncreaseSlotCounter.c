#include "../game/ov002_battle.h"

extern char gOv002_Duel_SlotCounter[];
extern int Card_GetSlotCounterLimit(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);

/* Whether Ov002_GetSlotCounterBelowLimit accepts the card in the slot (the link, effect or row it may
 * need is there) and its counter is below the card's limit. */
int Ov002_CanIncreaseSlotCounter(int player, int slot) {
    int limit = Card_GetSlotCounterLimit(Ov002_GetSlotCardId(player, slot));

    if (limit != 0 && Ov002_GetSlotCounterBelowLimit(player, slot) >= 0) {
        return limit > (u16)*(u32 *)(gOv002_Duel_SlotCounter + PLAYER_OFFSET(player) +
                                     SLOT_OFFSET(slot));
    }
    return 0;
}
