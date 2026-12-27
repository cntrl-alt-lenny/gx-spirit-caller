#include "ov002_core.h"

typedef unsigned short u16;

extern int Ov002_IsTargetStillThere(struct Ov002Self *self, int idx, int out);
extern int Ov002_EffectStillFitsSlot(struct Ov002Self *effect, int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern void Ov002_AddPlayerEffect(int player, int f0, int b, int c);

int Ov002_ResolveDoraOfFate(struct Ov002Self *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        unsigned int packed = Ov002_GetTargetSlot((struct node *)self, 0);
        int byte0 = packed & 0xff;
        int byte1 = ((unsigned short)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, byte0, byte1) != 0) {
            int r = Ov002_GetSlotLevel(byte0, byte1);
            Ov002_AddPlayerEffect(self->b0, self->f0, 0x11, (u16)r);
        }
    }
    return 0;
}
