/* Ov002_ResolveApprenticeMagician: gate on Ov002_IsTargetStillThere(self,0,NULL), split
 * Ov002_GetTargetSlot(self,0)'s u16 result into two bytes, and if
 * Ov002_EffectStillFitsSlot(self,byte0,byte1) is nonzero notify
 * func_ov002_021d90f0(byte0,byte1,1). Always returns 0. */
#include "ov002_core.h"
extern int Ov002_IsTargetStillThere(void *self, int idx, int *out);
struct Ov002Effect;
extern int Ov002_EffectStillFitsSlot(struct Ov002Effect *effect, int player, int slot);
extern void func_ov002_021d90f0(int a, int b, int c);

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
        func_ov002_021d90f0(byte0, byte1, 1);
    }
done:
    return 0;
}
