#include "../game/ov002_battle.h"
#include "../game/ov002_attack.h"

/* The selection handler expects a mask of actions allowed at this location. */
int Ov002_FilterAttackTarget(int player, int area, int index) {
    int attacker = BATTLE.player;
    int slot;

    if (player != attacker) {
        slot = area + index;
        if (slot <= LAST_MONSTER_SLOT &&
                Ov002_CanAttackMonster(attacker, BATTLE.slot, player, slot, 1) != 0) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
