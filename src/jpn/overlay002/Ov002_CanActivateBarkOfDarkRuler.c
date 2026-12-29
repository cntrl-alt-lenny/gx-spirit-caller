#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_slot_stats.h"

enum { TYPE_FIEND = 3 };

/* Before damage calculation, when a Fiend of this player battles a monster. */
int Ov002_CanActivateBarkOfDarkRuler(Ov002Effect *effect) {
    if (effect->event != EVENT_BEFORE_CALCULATION) {
        goto no;
    }
    if (BATTLE.direct != 0) {
        return 0;
    }
    if (BATTLE.player == effect->player) {
        if (Ov002_GetSlotType(BATTLE.player, BATTLE.slot) == TYPE_FIEND) {
            return 1;
        }
    }
    if (BATTLE.other == effect->player) {
        if (Ov002_GetSlotType(BATTLE.other, BATTLE.otherSlot) == TYPE_FIEND) {
            return 1;
        }
    }
no:
    return 0;
}
