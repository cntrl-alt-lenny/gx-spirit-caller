#include "../game/ov002_effect.h"

/* Ov002_StartReturnOfTheDoomed: tag6 != 0x23 → helper(bit0, 1, 1, 0); return 1. */

extern void Ov002_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov002_StartReturnOfTheDoomed(Ov002Effect *self) {
    if (self->event != 0x23) {
        Ov002_RequestDiscardAsCost(self->player, 1, 1, 0);
    }
    return 1;
}
