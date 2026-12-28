#include "../game/ov002_battle.h"

extern int Ov002_CanAttackMonster(int player, int slot, int targetPlayer, int targetSlot,
        int checkRestrictions);

/* The selection handler expects a mask of actions allowed at this location. */
int Ov002_FilterAttackTarget(int player, int area, int index) {
    int attacker = BATTLE.player;
    int slot;

    if (player == attacker) {
        goto invalid;
    }
    slot = area + index;
    if (slot > LAST_MONSTER_SLOT) {
        goto invalid;
    }
    if (Ov002_CanAttackMonster(attacker, BATTLE.slot, player, slot, 1) != 0) {
        return PICK_TARGET_MASK;
    }
invalid:
    return 0;
}
