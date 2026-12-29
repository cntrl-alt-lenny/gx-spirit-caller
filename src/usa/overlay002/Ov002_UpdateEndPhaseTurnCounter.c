#include "../game/ov002_turn.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

int Ov002_UpdateEndPhaseTurnCounter(int player, int effectId, int duration) {
    u32 index;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, effectId) != 0) {
        index = SLOT(player, PLAYER_EFFECTS).chain;
        while (index != 0) {
            Ov002Node *entry = &DUEL.nodes[index];
            index = entry->next;
            if (entry->kind == 1 && entry->effectId == effectId) {
                Ov002_QueueCommand((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_COUNTER,
                        effectId, 1, duration - entry->remainingTurnPairs);
            }
        }
    }
    return 1;
}
