#include "game/ov002_field.h"

extern int func_ov002_021b9e00(int player, int slot);
extern void func_ov002_021d91e0(int player, int slot, int change);

/* Takes all counters off the face-up cards for which Card_GetMaxCounters has a limit. */
int Ov002_ResolveExhaustingSpell(void) {
    int player;
    int slot;
    int i;

    for (i = 0; i < 2; i++) {
        player = DUEL.turnPlayer ^ i;
        for (slot = 0; slot <= FIELD_SLOT; slot++) {
            if (DUEL.players[player & 1].slots[slot].faceUp) {
                int counters = func_ov002_021b9e00(player, slot);

                if (counters) {
                    func_ov002_021d91e0(player, slot, -counters);
                }
            }
        }
    }
    return 0;
}
