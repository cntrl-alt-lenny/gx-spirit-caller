#include "../game/ov002_effect.h"

typedef unsigned short u16;
struct Cd3f4 { int _0; int f4; char _8[0x18]; int f20; };
extern struct Cd3f4 gOv002_Battle;
extern int Ov002_CanTargetSlot(Ov002Effect *effect, int player, int slot);

int Ov002_FitsSlotOwnTargetExceptStoredSlot(Ov002Effect *self, int player, int idx) {
    if (idx >= 5)
        return 0;
    if (self->player != player)
        return 0;
    if (Ov002_CanTargetSlot(self, player, idx) == 0)
        return 0;
    if (gOv002_Battle.f4 == player && gOv002_Battle.f20 == idx)
        return 0;
    return 1;
}
