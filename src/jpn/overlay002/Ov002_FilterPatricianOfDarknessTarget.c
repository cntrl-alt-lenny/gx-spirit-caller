#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"


extern int Ov002_CanAttackMonster(int player, int slot, int targetPlayer, int targetSlot,
        int checkRestrictions);

int Ov002_FilterPatricianOfDarknessTarget(int player, int area, int index) {
    int slot;
    if (player == TURN.requestPlayer) {
        slot = area + index;
        if (slot <= LAST_MONSTER_SLOT) {
            if (Ov002_CanAttackMonster(1 - player, REQUEST.values[1], player, slot, 1) != 0) {
                return PICK_TARGET_MASK;
            }
        }
    }
    return 0;
}
