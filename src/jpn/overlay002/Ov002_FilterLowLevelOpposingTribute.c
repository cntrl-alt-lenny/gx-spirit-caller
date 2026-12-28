#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);

int Ov002_FilterLowLevelOpposingTribute(int player, int area, int index) {
    int slot = area + index;
    int opponent;

    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }

    opponent = 1 - SUMMON.player;
    if (player != opponent) {
        return 0;
    }

    if (*(u16 *)(gOv002_Duel_SlotActive + (player & 1) * sizeof(Ov002Player) +
                 slot * sizeof(Ov002Slot)) == 0) {
        return 0;
    }

    if (Ov002_CanTribute(player, player, slot) == 0) {
        return 0;
    }

    if (Ov002_GetSlotLevel(player, slot) > 3) {
        return 0;
    }
    return PICK_TARGET_MASK;
}
