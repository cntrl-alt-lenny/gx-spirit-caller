/* Ov002_FitsSlotSerialSpell: copy the prior field (arg0[-24]) into arg0, run the
 * refresh sink (args passed through, result returned), then stamp arg0 with
 * 0x183e. */
#include "ov002_core.h"
extern int Ov002_EffectFitsSlot(void *effect, int player, int slot);
int Ov002_FitsSlotSerialSpell(void *arg0, int arg1, int arg2) {
    int r;
    *(u16 *)arg0 = *(u16 *)((char *)arg0 - 24);
    r = Ov002_EffectFitsSlot(arg0, arg1, arg2);
    *(u16 *)arg0 = 0x183e;
    return r;
}
