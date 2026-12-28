#include "../game/ov002_effect.h"

/* Ov002_ResolveFinalCountdown: if Ov002_SlotHasEffect(bit0, 11, f0) is clear, kick
 * Ov002_AddPlayerEffect with
 * the d008c CF0 value. */
#include "ov002_core.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);

int Ov002_ResolveFinalCountdown(Ov002Effect *self) {
    if (Ov002_SlotHasEffect(self->player, 0xB, self->id) == 0)
        Ov002_AddPlayerEffect(self->player, self->id, 5,
                            (u16)*(int *)(data_ov002_022d008c + 0xCF0));
    return 0;
}
