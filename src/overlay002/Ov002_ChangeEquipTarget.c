#include "ov002_core.h"

extern int func_ov002_021b3618(int lo, int hi);
extern int func_ov002_021b34f4(int lo2, int hi2, int lo, int hi);
extern void Ov002_QueueRemoveSlotEffectByPair(int lo2, int hi2, int arg0, int one);
extern void Ov002_QueueLinkSlots(int lo, int arg0, int arg1, int kind);

void Ov002_ChangeEquipTarget(int arg0, int arg1) {
    int lo = arg0 & 0xff;
    int hi = (arg0 >> 8) & 0xff;
    int kind;
    int result = func_ov002_021b3618(lo, hi);
    if (result == 0xffff) {
        kind = 10;
    } else {
        int lo2 = result & 0xff;
        int hi2 = (result >> 8) & 0xff;
        kind = func_ov002_021b34f4(lo2, hi2, lo, hi);
        Ov002_QueueRemoveSlotEffectByPair(lo2, hi2, arg0, 1);
    }
    Ov002_QueueLinkSlots(lo, arg0, arg1, kind);
}
