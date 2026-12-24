#include "../game/ov002_duel.h"

typedef struct {
    u16 field0;
    u16 player : 1;
    u16 unused1 : 13;
    u16 flip : 1;
    u16 unused2 : 1;
    u16 field4;
    u16 low : 8;
    u16 high : 8;
} Self;
struct Node0223def4 { char _pad[8]; u16 arr8[5]; u16 f18; };

extern int func_ov002_021b98d4(int player, int id);
extern int func_ov002_021b9ac0(Ov002CardWord *p);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
/* This caller supplies only r0-r1; remaining thunk arguments are not set. */
extern int func_ov002_021e0f5c();
extern int func_ov002_0223de04(struct Node0223def4 *self, int idx);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02233b60(Self *self) {
    int side = self->player ^ self->flip;
    int index;
    Ov002CardWord *entry;
    func_ov002_021e0f5c(1 - self->player, 2);
    if (!func_ov002_021bc538(side)) return 0;
    if (!func_ov002_021ca1d8(side)) return 0;
    if (self->high == 1) {
        index = func_ov002_021b98d4(side, func_ov002_0223de04((struct Node0223def4 *)self, 0));
        if (index >= 0) {
            entry = &data_ov002_022cf08c.players[side & 1].grave[index];
            if (!func_ov002_021b9ac0(entry)) return 0;
            func_ov002_0227acc8(side, entry, 1, self->field0 << 16);
        }
    }
    return 0;
}
