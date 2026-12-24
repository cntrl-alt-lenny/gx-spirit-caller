#include "game/ov002_duel.h"

struct Self { u16 f0; u16 bit:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce288;

extern int data_ov002_022cd744[];

extern void func_ov002_0226b094(int arg0, int arg1);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern int Ov002_FindInHandById(int player, int arg1);
extern int Ov002_FindCopyByCardId(int a, u32 b);
extern int func_ov002_021ae4bc(int self, int idx);
extern void func_ov002_021ae400(int a, int b);
extern void Ov002_QueueShowHandCard(int arg0, int arg1);
extern void Ov002_QueueSetLifePoints(int arg0, int arg1);
int Ov002_ResolveYuJoFriendship(struct Self *self) {
    int idx;
    int avg;
    switch (data_ov002_022ce288.state) {
    case 0x80:
        func_ov002_0226b094(1 - self->bit, self->f0);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cf16c.replyValues[0] != 0) return 0x78;
        Ov002_QueueCommand((u16)((self->bit ? 0x8000 : 0) | 0x5e), 0, 0, 0);
        return 0x7e;
    case 0x7e:
        if (Ov002_FindInHandById(self->bit, 0x167b) >= 0) {
            if (data_ov002_022cd744[self->bit] == 1) {
                data_ov002_022cf16c.dialogResult = 1;
            } else {
                func_ov002_021ae4bc(0x12b, Ov002_FindCopyByCardId(self->bit, 0x167b));
            }
            return 0x7d;
        } else {
            func_ov002_021ae400(self->bit, 0x12c);
            return 0;
        }
    case 0x7d:
        if (data_ov002_022cf16c.dialogResult == 0) return 0;
        idx = Ov002_FindInHandById(self->bit, 0x167b);
        Ov002_QueueShowHandCard(self->bit, data_ov002_022cf16c.players[self->bit & 1].hand[idx].index * 2 + data_ov002_022cf16c.players[self->bit & 1].hand[idx].player);
        return 0x78;
    case 0x78:
        Ov002_QueueCommand((u16)((self->bit ? 0x8000 : 0) | 0x5e), 1, 0, 0);
        avg = (data_ov002_022cf16c.players[0].lifePoints + data_ov002_022cf16c.players[1].lifePoints + 1) >> 1;
        Ov002_QueueSetLifePoints(1 - self->bit, avg);
        Ov002_QueueSetLifePoints(self->bit, avg);
        return 0;
    default:
        return 0;
    }
}
