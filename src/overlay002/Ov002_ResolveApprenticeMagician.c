/* Ov002_ResolveApprenticeMagician: gate on Ov002_IsTargetStillThere(self,0,NULL), split
 * Ov002_GetTargetSlot(self,0)'s u16 result into two bytes, and if
 * Ov002_EffectStillFitsSlot(self,byte0,byte1) is nonzero notify
 * Ov002_QueueChangeCappedCounters(byte0,byte1,1). Always returns 0. */
#include "ov002_core.h"
extern int Ov002_IsTargetStillThere(struct Ov002Effect *effect, int index, int *location);
struct Ov002Effect;
extern int Ov002_EffectStillFitsSlot(struct Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueChangeCappedCounters(int player, int slot, int change);

struct Ov002Effect;
int Ov002_ResolveApprenticeMagician(struct Ov002Effect *self) {
    int byte0, byte1;
    int v;
    if (Ov002_IsTargetStillThere(self, 0, 0) == 0) {
        goto done;
    }
    v = Ov002_GetTargetSlot(self, 0);
    byte0 = v & 0xff;
    byte1 = ((unsigned short)v >> 8) & 0xff;
    if (Ov002_EffectStillFitsSlot(self, byte0, byte1) != 0) {
        Ov002_QueueChangeCappedCounters(byte0, byte1, 1);
    }
done:
    return 0;
}
