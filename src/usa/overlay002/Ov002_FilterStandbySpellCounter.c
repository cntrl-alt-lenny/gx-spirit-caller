#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_selection.h"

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
