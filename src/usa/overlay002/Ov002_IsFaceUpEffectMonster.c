/* Ov002_IsFaceUpEffectMonster: query whether player's slot `idx` is a live,
 * enabled one with card.id!=0 (idx<5, active set), then defer to
 * func_ov002_021b8f20(player, idx) for the final boolean. */
#include "../game/ov002_duel.h"
#include "ov002_core.h"

extern int func_ov002_021b8f20(int player, int slot);

int Ov002_IsFaceUpEffectMonster(void *self, int player, int idx) {
    (void)self;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0)
        return 0;
    if (idx >= 5) return 0;
    {
        unsigned short flag =
            data_ov002_022cf08c.players[player & 1].slots[idx].active;
        if (flag == 0) return 0;
    }
    return (func_ov002_021b8f20(player, idx) != 0) ? 1 : 0;
}
