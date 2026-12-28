#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern int Ov002_GetSlotSpellCounterCount(int player, int slot);

int Ov002_FilterStandbySpellCounter(int player, int area, int index) {
    int slot = area + index;
    if (slot <= FIELD_SLOT) {
        if (player == (DUEL.turnPlayer ^ DUEL.phaseSubstep)) {
            if (Ov002_GetSlotSpellCounterCount(player, slot) != 0) {
                return PICK_TARGET_MASK;
            }
        }
    }
    return 0;
}
