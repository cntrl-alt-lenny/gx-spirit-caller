#include "ov002_core.h"

extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern char gOv002_Battle[];

struct Self022026f0 {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short fivebit : 5;
    unsigned short sixbit : 6;
    unsigned short _pad : 4;
};

int Ov002_CanActivateInjectionFairyLily(struct Self022026f0 *self) {
    int b0, fivebit;
    if (self->sixbit != 13) {
        return 0;
    }
    b0 = self->b0;
    fivebit = self->fivebit;
    if (Ov002_SlotHasEffectValue(b0, fivebit, self->f0, 0) != 0) {
        return 0;
    }
    if (*(int *)(gOv002_Battle + 0) != self->b0 || *(int *)(gOv002_Battle + 0x1c) != self->fivebit) {
        if (*(int *)(gOv002_Battle + 4) != self->b0 || *(int *)(gOv002_Battle + 0x20) != self->fivebit) {
            goto ret0;
        }
    }
    return 1;
ret0:
    return 0;
}
