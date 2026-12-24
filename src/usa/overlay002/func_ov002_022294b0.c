#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 bit:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern void func_ov002_0226afa4(int arg0, int arg1);
extern void func_ov002_021d46ac(u16 a0, u16 a1, u16 a2, u16 a3);
extern int func_ov002_021c3a80(int player, int arg1);
extern int func_ov002_021b96f4(int a, u32 b);
extern int func_ov002_021ae3dc(int self, int idx);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021e269c(int arg0, int arg1);
extern void func_ov002_021df64c(int arg0, int arg1);
int func_ov002_022294b0(struct Self *self) {
    int idx;
    int avg;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        func_ov002_0226afa4(1 - self->bit, self->f0);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cf08c.replyValues[0] != 0) return 0x78;
        func_ov002_021d46ac((u16)((self->bit ? 0x8000 : 0) | 0x5e), 0, 0, 0);
        return 0x7e;
    case 0x7e:
        if (func_ov002_021c3a80(self->bit, 0x167b) >= 0) {
            if (data_ov002_022cd664[self->bit] == 1) {
                data_ov002_022cf08c.dialogResult = 1;
            } else {
                func_ov002_021ae3dc(0x12b, func_ov002_021b96f4(self->bit, 0x167b));
            }
            return 0x7d;
        } else {
            func_ov002_021ae320(self->bit, 0x12c);
            return 0;
        }
    case 0x7d:
        if (data_ov002_022cf08c.dialogResult == 0) return 0;
        idx = func_ov002_021c3a80(self->bit, 0x167b);
        func_ov002_021e269c(self->bit, data_ov002_022cf08c.players[self->bit & 1].hand[idx].index * 2 + data_ov002_022cf08c.players[self->bit & 1].hand[idx].player);
        return 0x78;
    case 0x78:
        func_ov002_021d46ac((u16)((self->bit ? 0x8000 : 0) | 0x5e), 1, 0, 0);
        avg = (data_ov002_022cf08c.players[0].lifePoints + data_ov002_022cf08c.players[1].lifePoints + 1) >> 1;
        func_ov002_021df64c(1 - self->bit, avg);
        func_ov002_021df64c(self->bit, avg);
        return 0;
    default:
        return 0;
    }
}
