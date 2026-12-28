#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

/* Interior label at the first slot's counter. */
extern char gOv002_Duel_SlotCounter[];
enum { MASK_OF_RESTRICT = 0x13f2 };

extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_GetHandCardLevel(int side, int copy);

int Ov002_FilterAncientGearCastle(int player, int area, int index) {
    int slot = area + index;

    if (SUMMON.player != player) {
        return 0;
    }
    if (slot < FIRST_BACK_ROW) {
        return 0;
    }
    if (slot >= FIELD_SLOT) {
        return 0;
    }
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) != 0) {
        return 0;
    }
    if (Ov002_IsCardActiveAt(player, slot, ANCIENT_GEAR_CASTLE) == 0) {
        goto ret0;
    }
    {
        int level = Ov002_GetHandCardLevel(SUMMON.player, SUMMON.copy);
        int required = (level >= 7 ? 1 : 0) + 1;
        int playerOffset = (SUMMON.player & 1) * sizeof(Ov002Player);
        int counters = *(int *)(gOv002_Duel_SlotCounter + playerOffset + slot * sizeof(Ov002Slot));
        if ((u32)counters >= (u32)required) {
            return PICK_TARGET_MASK;
        }
    }
ret0:
    return 0;
}
