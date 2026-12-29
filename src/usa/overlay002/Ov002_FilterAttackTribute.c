#include "../game/ov002_battle.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

/* A monster cannot tribute itself to pay for its own attack. */
int Ov002_FilterAttackTribute(int player, int area, int index) {
    int slot = area + index;

    if (slot <= LAST_MONSTER_SLOT &&
        Ov002_CanTribute(BATTLE.player, player, slot) != 0) {
        if (player != BATTLE.player || BATTLE.slot != slot) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
