#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern int func_ov002_021b9d20(int arg0, int arg1);

int Ov002_FilterStandbySpellCounter(int player, int area, int index) {
    int slot = area + index;
    if (slot <= FIELD_SLOT) {
        if (player == (DUEL.turnPlayer ^ DUEL.phaseSubstep)) {
            if (func_ov002_021b9d20(player, slot) != 0) {
                return PICK_TARGET_MASK;
            }
        }
    }
    return 0;
}
