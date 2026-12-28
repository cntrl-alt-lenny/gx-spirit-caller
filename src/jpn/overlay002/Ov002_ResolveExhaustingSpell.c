#include "../game/ov002_field.h"

extern int Ov002_GetSlotSpellCounterCount(int player, int slot);
extern void Ov002_QueueChangeCappedCounters(int player, int slot, int change);

/* Takes all counters off the face-up cards for which Card_GetMaxCounters has a limit. */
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
