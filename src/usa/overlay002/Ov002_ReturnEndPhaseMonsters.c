#include "../game/ov002_turn.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ReturnEndPhaseMonsters(u32 turnPlayer, u16 effectId) {
    while (DUEL.scanIndex < 2 * MONSTER_SLOTS) {
        u32 scan = DUEL.scanIndex;
        int player;
        int slot;
        player = turnPlayer ^ (scan / MONSTER_SLOTS);
        slot = DUEL.scanIndex % MONSTER_SLOTS;
        if (SLOT(player, slot).card.id != 0 && Ov002_SlotHasEffect(player, slot, effectId) != 0) {
            if (Ov002_ReturnSlotToHandBySourceCardId(player, slot, 0, effectId) == 0) {
                Ov002_QueueRemoveSlotEffect(player, slot, effectId, 1);
            }
            DUEL.scanIndex++;
            return 0;
        }
        DUEL.scanIndex++;
    }
    return 1;
}
