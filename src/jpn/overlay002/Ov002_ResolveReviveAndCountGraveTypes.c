#include "../game/ov002_duel.h"

struct Ov002Self { u16 f0; u16 b0:1; };
struct Self0220e650 { u16 f0; u16 b0:1; u16 mid:13; u16 b14:1; u16 b15:1; u16 _pad4; u16 f6_lo:8; u16 f6_hi:8; };
extern struct { char pad[0x5a8]; int state; } data_ov002_022ce1a8;

extern int Ov002_CountInGraveByType(int player, int arg1);
extern int func_ov002_021d5918(struct Ov002Self *arg0, int arg1,
                               int arg2, u16 arg3, u16 arg4, u16 arg5);
extern int Ov002_TrySummonSingleGraveTarget(struct Self0220e650 *self);
int Ov002_ResolveReviveAndCountGraveTypes(struct Ov002Self *self) {
    int total;
    int i;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_TrySummonSingleGraveTarget((struct Self0220e650 *)self)) return 0x7f;
        break;
    case 0x7f:
        total = 0;
        total += Ov002_CountInGraveByType(self->b0, 0xb) * 200;
        total += Ov002_CountInGraveByType(self->b0, 0xd) * 200;
        total += Ov002_CountInGraveByType(self->b0, 0x10) * 200;
        if (total == 0) return 0;
        for (i = 0; i < 5; i++) {
            if (data_ov002_022cf08c.players[(1 - self->b0) & 1].slots[i].card.id && data_ov002_022cf08c.players[(1 - self->b0) & 1].slots[i].active) {
                func_ov002_021d5918(self, 1 - self->b0, i, self->f0, 2, (u16)total);
            }
        }
        break;
    }
    return 0;
}
