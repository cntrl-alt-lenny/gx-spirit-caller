#include "../game/ov002_tables.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_stats.h"

int Ov002_StandbyCard4920(int turnPlayer) {
    u32 slot;
    for (slot = DUEL.scanIndex; slot <= LAST_MONSTER_SLOT; slot = ++DUEL.scanIndex) {
        if (Ov002_IsCardActiveAt(turnPlayer, slot, 0x1338) &&
                Ov002_CountMonsters(turnPlayer) == 1) {
            Ov002Slot *entry = &SLOT(turnPlayer, slot);
            Ov002_QueueCardActivation(turnPlayer, slot, COPY(entry->card));
            if (SLOT(turnPlayer, slot).battlePosition == 0) {
                Ov002_QueueChangePosition(turnPlayer, slot, 0, 0, 0x1338, 0);
            }
            Ov002_QueueSetSlotFlag(turnPlayer, slot, 0x15, 1);
            DUEL.scanIndex++;
            return 0;
        }
    }
    return 1;
}
