#include "../game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; int result; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int func_0202e1e0(int x);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern int func_ov002_021ae434(int a, int b, int c, int d, int e, int f);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void func_ov002_0226afe0(int arg0, int arg1, int arg2);
int func_ov002_022229bc(struct Self *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (data_ov002_022cf08c.players[self->player & 1].deckCount == 0) return 0;
        if (data_ov002_022cd664[self->player] == 0)
            func_ov002_021af8f0(self->player, 5, self->id, 0);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cf08c.players[self->player & 1].deckCount < 2) return 0;
        if (data_ov002_022cd664[self->player] == 1) {
            data_ov002_022cf08c.dialogResult = func_0202e1e0(data_ov002_022cf08c.players[self->id & 1].deck[0].id) == 0;
        } else {
            func_ov002_021ae434(0x126, 0x1b6, 0x1b7, 0, 0, 15);
        }
        return 0x7e;
    case 0x7e:
        data_ov002_022ce1a8.result = data_ov002_022cf08c.dialogResult;
        func_ov002_0226afe0(1 - self->player, self->id, data_ov002_022cf08c.dialogResult);
        return 0x7d;
    case 0x7d:
        if (data_ov002_022ce1a8.result != 0) {
            u32 player = self->player;
            u32 flag = player ? 0x8000 : 0;
            Ov002CardWord *card = data_ov002_022cf08c.players[player & 1].deck;
            func_ov002_021d46ac((u16)(0x57 | flag), 13, (u16)(card->index * 2 + card->player), 1);
        }
        return 0;
    default:
        return 0;
    }
}
