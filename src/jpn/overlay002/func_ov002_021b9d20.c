#include "../game/ov002_battle.h"

extern char gOv002_Duel_SlotCounter[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_GetMaxCounters(int card);

/* The slot's counter if Card_GetMaxCounters allows the card any, else 0. */
int func_ov002_021b9d20(int player, int slot) {
    if (Card_GetMaxCounters(Ov002_GetSlotCardId(player, slot)) == 0) {
        return 0;
    }
    return *(int *)(gOv002_Duel_SlotCounter + PLAYER_OFFSET(player) + SLOT_OFFSET(slot));
}
