#include "../game/ov002_battle.h"

extern u32 gOv002_SavedTargetCopies[]; /* Saved target copies. */
extern u32 gOv002_SavedTargetCounts[]; /* Saved record counts. */

/* Once damage starts, changes to unselected targets no longer matter. */
int Ov002_HaveBattleParticipantsChanged(void) {
    u32 copy;
    int target;
    Ov002Slot *slot;

    slot = &DUEL.players[BATTLE.player & 1].slots[BATTLE.slot];
    copy = COPY(slot->card);
    if (BATTLE.snapshot.attackerCopy != copy ||
        BATTLE.snapshot.attackerCount != DUEL.records[BATTLE.snapshot.attackerCopy].count) {
        return 1;
    }
    if (BATTLE.direct == 0) {
        target = BATTLE.otherSlot;
        slot = &DUEL.players[BATTLE.other & 1].slots[target];
        if (gOv002_SavedTargetCopies[target] != COPY(slot->card) ||
            gOv002_SavedTargetCounts[target] !=
                DUEL.records[gOv002_SavedTargetCopies[target]].count) {
            return 1;
        }
    }
    return 0;
}
