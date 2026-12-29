#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_tables.h"

enum { THE_WICKED_WORM_BEAST = 0xfbd };

int Ov002_EndPhaseTheWickedWormBeast(int turnPlayer) {
    unsigned slot = DUEL.scanIndex;
    while (slot <= LAST_MONSTER_SLOT) {
        if (Ov002_IsCardActiveAt(turnPlayer, slot, THE_WICKED_WORM_BEAST) != 0) {
            Ov002Slot *entry = &SLOT(turnPlayer, slot);
            Ov002_QueueCardActivation(turnPlayer, slot, COPY(entry->card));
            Ov002_ReturnSlotToHandBySourceCardId(turnPlayer, slot, 0, 0);
            DUEL.scanIndex++;
            return 0;
        }
        slot = DUEL.scanIndex + 1;
        DUEL.scanIndex = slot;
    }
    return 1;
}
