#include "../game/ov002_effect.h"

typedef unsigned short u16;
typedef unsigned int u32;
extern int Ov002_CanActivateSummonFromBothGraves(Ov002Effect *self, Ov002Effect *unused1);
int Ov002_CanActivateTheGraveOfEnkindling(Ov002Effect *self, Ov002Effect *p1) {
    if (self->event == 0x16 && self->eventPlayer == self->player && self->eventSlot <= 4 && self->valueBit15 != 0 && self->valueBits19_22 == 0xe) {
        return Ov002_CanActivateSummonFromBothGraves(self, p1);
    }
    return 0;
}
