#include "game/ov002_duel.h"

struct State { char pad[0x5a8]; int state; int flag; };
struct Self { u16 value; u16 bit:1; u16 :15; char pad[8]; u16 amount; };
extern struct State data_ov002_022ce288;

extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int arg0, int idx, int arg2);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226b054(int arg0);
extern void func_ov002_0226b194(int arg0, int arg1, int arg2);
int Ov002_ResolveDeSpellGermWeapon(struct Self *self) {
    int amount = self->amount;
    int i;
    switch (data_ov002_022ce288.state) {
    case 0x80:
        data_ov002_022ce288.flag = Ov002_ListCards(1-self->bit, self->value, 0) < amount;
        func_ov002_0226b194(1-self->bit, self->value, amount);
        return 0x7f;
    case 0x7f:
        for (i = 0; i < data_ov002_022cf16c.replyValues[0]; i++)
            Ov002_QueueRemoveFromPlayOrSendToGrave(1-self->bit, data_ov002_022cf16c.replyValues[i + 1], 1);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022ce288.flag != 0)
            func_ov002_0226b054(self->bit);
        return 0x7d;
    case 0x7d:
        Ov002_QueueDeckShuffle(1-self->bit);
        return 0;
    default:
        return 0;
    }
}
