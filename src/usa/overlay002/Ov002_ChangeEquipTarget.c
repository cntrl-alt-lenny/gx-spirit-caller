#include "ov002_core.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern void Ov002_QueueRemoveSlotEffectByPair(int lo2, int hi2, int arg0, int one);
extern void Ov002_QueueLinkSlots(int flag, int arg0, int arg1, int mode);

void Ov002_ChangeEquipTarget(int arg0, int arg1) {
    int lo = arg0 & 0xff;
    int hi = (arg0 >> 8) & 0xff;
    int kind;
    int result = Ov002_GetEquippedSlot(lo, hi);
    if (result == 0xffff) {
        kind = 10;
    } else {
        int lo2 = result & 0xff;
        int hi2 = (result >> 8) & 0xff;
        kind = Ov002_GetSlotLinkKind(lo2, hi2, lo, hi);
        Ov002_QueueRemoveSlotEffectByPair(lo2, hi2, arg0, 1);
    }
    Ov002_QueueLinkSlots(lo, arg0, arg1, kind);
}
