#include "../game/ov002_duel.h"

typedef struct {
    u16 w0;
    u16 bit0:1;
    u16 pad1:13;
    u16 bit14:1;
    u16 pad15:1;
    u16 pad4[2];
    u16 count;
} S021ff3bc;
struct State { char pad[0x5a8]; int state; int selected; };
extern struct State data_ov002_022ce1a8;

extern void func_ov002_021ae320(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern u32 *func_ov002_021aff6c(int id);
extern int Ov002_CountInGrave(int a, int b);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_CountFreeMonsterZonesFor(int unused_a, int b);
extern int func_ov002_021ff2cc(S021ff3bc *p, int unused1);
extern int func_ov002_0223f5dc(S021ff3bc *p);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int Ov002_ResolveDesFrog(S021ff3bc *self, int arg) {
    int side = self->bit0 ^ self->bit14;
    int n;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_021ff2cc(self, arg) == 0) return 0;
        n = Ov002_CountInGrave(side, 0x1919);
        data_ov002_022ce1a8.selected = n;
        if (n >= Ov002_CountFreeMonsterZonesFor((int)self, side))
            n = Ov002_CountFreeMonsterZonesFor((int)self, side);
        data_ov002_022ce1a8.selected = n;
        if (n == 0) return 0;
        if (Ov002_ListCards(side, self->w0, func_ov002_0223f5dc(self)) == 0) {
            func_ov002_021ae320(side, 0x122);
            return 0x78;
        }
        func_ov002_021ae320(side, 0x11d);
        return 0x7f;
    case 0x7f:
        n = data_ov002_022ce1a8.selected;
        if (n >= 0x20) n = 0x20;
        Ov002_OpenCardList(side, n + 0x27, self->w0, func_ov002_0223f5dc(self));
        return 0x7e;
    case 0x7e:
        func_ov002_021e2a4c();
        self->count = data_ov002_022cf08c.dialogResult;
        data_ov002_022ce1a8.selected = 0;
        return 0x7d;
    case 0x7d:
        if (data_ov002_022ce1a8.selected < self->count) {
            func_ov002_0227acc8(side, func_ov002_021aff6c(data_ov002_022ce1a8.selected + 1), 1, self->w0 << 16);
            data_ov002_022ce1a8.selected++;
            return 0x7d;
        }
        func_ov002_021e2b6c();
        return 0x64;
    case 0x78:
        Ov002_QueueSetHandOpen(side, 1);
        return 0x77;
    case 0x77:
        func_ov002_0226af64(1 - side);
        return 0x76;
    case 0x76:
        Ov002_QueueSetHandOpen(side, 0);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(side);
        return 0;
    }
    return 0;
}
