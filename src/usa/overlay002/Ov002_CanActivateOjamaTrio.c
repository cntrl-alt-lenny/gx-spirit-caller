#include "../game/ov002_effect.h"

/* Ov002_CanActivateOjamaTrio: three guards on self->player:
 * require Ov002_CanSpecialSummon(bit0), require 021ca310(bit0, 0x1670), then report
 * Ov002_CountFreeMonsterZonesFor(self, 1 - bit0) >= 3. */

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

int Ov002_CanActivateOjamaTrio(Ov002Effect *self) {
    if (Ov002_CanSpecialSummon(self->player) == 0)
        return 0;
    if (Ov002_IsSummonTypeAndAttributeAllowed(self->player, 0x1670) == 0)
        return 0;
    return Ov002_CountFreeMonsterZonesFor(self, 1 - self->player) >= 3;
}
