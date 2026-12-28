#include "../game/ov002_battle.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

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
