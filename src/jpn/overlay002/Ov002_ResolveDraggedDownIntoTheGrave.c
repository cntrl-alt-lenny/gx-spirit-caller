#include "../game/ov002_duel.h"

struct State { char pad[0x5a8]; int state; int count; };
struct Self { u16 value; u16 bit:1; u16 :15; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_DiscardHandCard(int arg0, int arg1, int arg2);
extern int Ov002_DrawCards(int player, int count);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);
int Ov002_ResolveDraggedDownIntoTheGrave(struct Self *self) {
    int x = data_ov002_022cf08c.turnPlayer ^ data_ov002_022ce1a8.count;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (data_ov002_022cf08c.players[0].handCount == 0 || data_ov002_022cf08c.players[1].handCount == 0) return 0;
        data_ov002_022ce1a8.count = 0;
        func_ov002_021e2a4c();
        return 0x7f;
    case 0x7f:
        Ov002_RequestChooseOtherHandCard(x, self->value, 1);
        return 0x7e;
    case 0x7e:
        Ov002_DiscardHandCard((1-x), data_ov002_022cf08c.replyValues[0], (1-x) != self->bit);
        return 0x7d;
    case 0x7d:
        if (++data_ov002_022ce1a8.count < 2) return 0x7f;
        func_ov002_021e2b6c();
        return 0x7c;
    case 0x7c:
        func_ov002_021e2a4c();
        Ov002_DrawCards(self->bit, 1);
        Ov002_DrawCards(1-self->bit, 1);
        func_ov002_021e2b6c();
        return 0;
    default: return 0;
    }
}
