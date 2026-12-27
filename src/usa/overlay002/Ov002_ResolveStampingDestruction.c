#include "ov002_core.h"

extern int Ov002_IsTargetStillThere(struct Ov002Self *self, int idx, int out);
extern int Ov002_EffectStillFitsSlot(struct Ov002Self *effect, int player, int slot);
extern int Ov002_TryDestroySlot(struct Ov002Self *self, int player, int idx);
extern int Ov002_DealEffectDamage(struct Ov002Self *card, int side, int amount);

int Ov002_ResolveStampingDestruction(struct Ov002Self *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        unsigned int packed = Ov002_GetTargetSlot((struct node *)self, 0);
        int byte0 = packed & 0xff;
        int byte1 = ((unsigned short)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, byte0, byte1) != 0) {
            func_ov002_021e2a4c();
            if (Ov002_TryDestroySlot(self, byte0, byte1) != 0) {
                Ov002_DealEffectDamage(self, byte0, 0x1f4);
            }
            func_ov002_021e2b6c();
        }
    }
    return 0;
}
