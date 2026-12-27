/* Ov002_ResolveFinalCountdown: if Ov002_SlotHasEffect(bit0, 11, f0) is clear, kick
 * Ov002_AddPlayerEffect with
 * the d008c CF0 value. */
#include "ov002_core.h"
struct Func02229ca4F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct Func02229ca4Self {
    unsigned short f0;
    struct Func02229ca4F2 f2;
};
extern int Ov002_SlotHasEffect(unsigned int player, int slot, unsigned int effectId);
extern void Ov002_AddPlayerEffect(unsigned int player, unsigned int f0, int c, int d);

int Ov002_ResolveFinalCountdown(struct Func02229ca4Self *self) {
    if (Ov002_SlotHasEffect(self->f2.bit0, 0xB, self->f0) == 0)
        Ov002_AddPlayerEffect(self->f2.bit0, self->f0, 5,
                            (u16)*(int *)(data_ov002_022d008c + 0xCF0));
    return 0;
}
