#include "../game/ov002_field.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_queue.h"

/* Takes all counters off the face-up cards for which Card_GetSpellCounterLimit has a limit. */
int Ov002_ResolveExhaustingSpell(void) {
    int player;
    int slot;
    int i;

    for (i = 0; i < 2; i++) {
        player = DUEL.turnPlayer ^ i;
        for (slot = 0; slot <= FIELD_SLOT; slot++) {
            if (DUEL.players[player & 1].slots[slot].faceUp) {
                int counters = Ov002_GetSlotSpellCounterCount(player, slot);

                if (counters) {
                    Ov002_QueueChangeCappedCounters(player, slot, -counters);
                }
            }
        }
    }
    return 0;
}
