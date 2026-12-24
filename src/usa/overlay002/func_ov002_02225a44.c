#include "../game/ov002_duel.h"

struct Self { u16 id; u16 bit:1; u16 slot:5; u16 rest:10; u16 flags:6; u16 value:9; u16 spare:1; };

extern struct { char pad[0x5a8]; int state; } data_ov002_022ce1a8;
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern int *func_ov002_021afa94(void);
extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021e19fc(int arg0, int arg1, int arg2);
extern int func_ov002_021e277c(int arg0);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
int func_ov002_02225a44(struct Self *self) {
    Ov002CardWord *p;
    unsigned int value;
    Ov002CardWord *q;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_022535a4(self->bit, self->id, 0) == 0) {
            *(u16 *)((char *)self + 4) |= 8;
            return 0;
        }
        func_ov002_021ae320(self->bit, 0x5e);
        return 0x7f;
    case 0x7f:
        func_ov002_021af8f0(self->bit, 6, self->id, 0);
        return 0x7e;
    case 0x7e:
        p = (Ov002CardWord *)func_ov002_021afa94();
        value = ((Ov002CardWord *)func_ov002_021afa94())->index * 2 + p->player;
        func_ov002_021e19fc(self->bit, value, 0x80);
        q = &data_ov002_022cf08c.players[self->bit & 1].slots[self->slot].card;
        if (q->index * 2 + q->player == self->value)
            func_ov002_021d58dc(self->bit, self->slot, self->id, 3, (u16)value);
        func_ov002_021e277c(self->bit);
        return 0;
    }
    return 0;
}
