#include "game/ov002_areas.h"

extern int Ov002_CanAttack(int player, int slot, int mode);
extern int Ov002_CanAttackMonster(int player, int slot, int targetPlayer, int targetSlot,
        int checkRestrictions);
extern int Ov002_CanAttackDirectlyWithoutBlockers(int player, int slot);
extern int Ov002_GetDirectAttackEffectMode(int player, int slot, int includeOwn);

/* Whether the monster can attack and has a target: the other player or a monster. */
int Ov002_HasAttackOption(int player, int slot, int mode) {
    int target;

    if (Ov002_CanAttack(player, slot, mode) == 0) return 0;
    if (Ov002_CanAttackDirectlyWithoutBlockers(player, slot) != 0) return 1;
    if (Ov002_GetDirectAttackEffectMode(player, slot, 1) != 0) return 1;
    for (target = 0; target <= LAST_MONSTER_SLOT; target++) {
        if (Ov002_CanAttackMonster(player, slot, 1 - player, target, 1) != 0) return 1;
    }
    return 0;
}
