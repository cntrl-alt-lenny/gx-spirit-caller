#include "../game/ov002_effect.h"

/* Ov002_StartDandylion: Ov002_CanSpecialSummon predicate keyed on bit14 ^ bit0 — require
 * Ov002_CountFreeMonsterZonesFor(self, key) >= 2, then report Ov002_CanSpecialSummon(key) nonzero.
 * */

extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_CanSpecialSummon(int player);

int Ov002_StartDandylion(Ov002Effect *self) {
    int key = self->player ^ self->swapPlayer;
    if (Ov002_CountFreeMonsterZonesFor(self, key) < 2)
        return -1;
    if (Ov002_CanSpecialSummon(key) != 0)
        return 1;
    return -1;
}
