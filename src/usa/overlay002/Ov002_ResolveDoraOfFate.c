#include "ov002_core.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ResolveDoraOfFate(Ov002Effect *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        unsigned int packed = Ov002_GetTargetSlot(self, 0);
        int byte0 = packed & 0xff;
        int byte1 = ((unsigned short)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, byte0, byte1) != 0) {
            int r = Ov002_GetSlotLevel(byte0, byte1);
            Ov002_QueueAddPlayerEffect(self->player, self->id, 0x11, (u16)r);
        }
    }
    return 0;
}
