#include "../game/ov002_duel.h"

struct Self { u16 id; u16 bit:1; u16 rest:15; };

extern int data_ov002_022cd664[];
extern struct { char pad[0x5a8]; int state; int step; } data_ov002_022ce1a8;
extern unsigned int func_0202b824(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021ae434(int a, int b, int c, int d, int e, int f);
extern int func_ov002_021c97ac(int player, int kind, int extra);
extern void func_ov002_021d86ec(int arg0);
extern void func_ov002_021df64c(int arg0, int arg1);
extern void func_ov002_021e2728(int player);
extern int func_ov002_021e277c(int arg0);
extern void func_ov002_0226afe0(int arg0, int arg1, int arg2);
int func_ov002_02225d64(struct Self *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (data_ov002_022cf08c.players[self->bit & 1].deckCount == 0) return 0;
        if (data_ov002_022cd664[self->bit] == 1)
            data_ov002_022cf08c.dialogResult = 0;
        else
            func_ov002_021ae434(0x104, 0x1b8, 0x1b9, 0x1ba, 0, 15);
        return 0x7f;
    case 0x7f:
        data_ov002_022ce1a8.step = data_ov002_022cf08c.dialogResult;
        func_ov002_0226afe0(1-self->bit, self->id, data_ov002_022cf08c.dialogResult);
        return 0x7e;
    case 0x7e:
        if (func_ov002_021c97ac(self->bit, 13, 0) == 0) {
            func_ov002_021e2728(self->bit);
            func_ov002_021d86ec(self->bit);
            func_ov002_021e2728(self->bit);
        }
        return 0x7d;
    case 0x7d: {
        int id = data_ov002_022cf08c.players[self->bit & 1].deck[0].id;
        switch (data_ov002_022ce1a8.step) {
        case 0: if (!func_0202e1e0(id)) return 0x64; break;
        case 1: if (func_0202b824(id) != 0x16) return 0x64; break;
        case 2: if (func_0202b824(id) != 0x17) return 0x64; break;
        }
        func_ov002_021df64c(self->bit, data_ov002_022cf08c.players[(1-self->bit)&1].lifePoints);
        func_ov002_021df64c(1-self->bit, data_ov002_022cf08c.players[self->bit&1].lifePoints);
        return 0x64;
    }
    case 0x64:
        func_ov002_021e277c(self->bit);
        return 0;
    }
    return 0;
}
