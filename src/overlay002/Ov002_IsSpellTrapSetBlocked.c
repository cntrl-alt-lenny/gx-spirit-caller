#include "game/ov002_areas.h"

/* Ov002_IsSpellTrapSetBlocked: short-circuit chain of phase predicates for arg0. */
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Card_IsPlacedByEffectOnly(int card);
int Ov002_IsSpellTrapSetBlocked(int arg0) {
    if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, 0x1407) != 0)
        return 1;
    if (Ov002_IsCardProhibited(arg0, -1) != 0)
        return 1;
    return Card_IsPlacedByEffectOnly(arg0);
}
