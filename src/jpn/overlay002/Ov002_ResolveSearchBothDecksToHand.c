#include "../game/ov002_duel.h"

struct Obj { u16 id; u16 pad[3]; u16 values[2]; };
struct State { char pad[0x5a8]; int state; int count; };
extern struct State data_ov002_022ce1a8;

extern void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_ListCards(int player, int card, int filter);
extern void func_ov002_0226af64(int player);
extern void Ov002_RequestCardListChoice(int player, int effectId, int value);
int Ov002_ResolveSearchBothDecksToHand(struct Obj *self) {
    int state = data_ov002_022ce1a8.state;
    int side = data_ov002_022cf08c.turnPlayer ^ data_ov002_022ce1a8.count;
    switch (state) {
    case 0x80:
        data_ov002_022ce1a8.count = 0;
        self->values[0] = 0;
        self->values[1] = 0;
        return 0x7f;
    case 0x7f:
        if (Ov002_ListCards(side, self->id, 0) == 0) return 0x79;
        Ov002_RequestCardListChoice(side, self->id, 0);
        return 0x7e;
    case 0x7e:
        self->values[side] = data_ov002_022cf08c.replyValues[1];
        return 0x78;
    case 0x79:
        func_ov002_0226af64(1 - side);
        return 0x78;
    case 0x78:
        if (++data_ov002_022ce1a8.count < 2) return 0x7f;
        data_ov002_022ce1a8.count = 0;
        return 0x77;
    case 0x77:
        if (self->values[side] != 0) {
            Ov002_AddDeckCardToHand(side, Ov002_GetCardWordByCopy(self->values[side]));
        }
        return ++data_ov002_022ce1a8.count < 2 ? 0x77 : 0x6e;
    case 0x6e:
        Ov002_QueueDeckShuffle(data_ov002_022cf08c.turnPlayer);
        Ov002_QueueDeckShuffle(1 - data_ov002_022cf08c.turnPlayer);
        return 0;
    default:
        return 0;
    }
}
