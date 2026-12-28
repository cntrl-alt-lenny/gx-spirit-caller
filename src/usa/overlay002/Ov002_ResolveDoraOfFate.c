#include "ov002_core.h"
#include "../game/ov002_effect.h"

extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveDoraOfFate(Ov002Effect *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        unsigned int packed = Ov002_GetTargetSlot(self, 0);
        int byte0 = packed & 0xff;
        int byte1 = ((unsigned short)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, byte0, byte1) != 0) {
            int r = Ov002_GetSlotLevel(byte0, byte1);
            Ov002_AddPlayerEffect(self->player, self->id, 0x11, (u16)r);
        }
    }
    return 0;
}
