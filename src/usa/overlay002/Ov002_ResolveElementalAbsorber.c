#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short bit : 1; unsigned short row : 5; } Self;
struct Global { char pad[0x5a8]; int state; };
extern struct Global data_ov002_022ce1a8;

extern unsigned int Card_GetAttribute(int id);
extern int Ov002_CountMonstersInHand(int idx);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int player, void *card, int flag);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_RequestChooseHandCard(int player, int effectId);
extern void Ov002_RequestCardPrompt(int player, int effectId);

int Ov002_ResolveElementalAbsorber(Self *self) {
    int i;
    int attr;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_CountMonstersInHand(self->bit) == 0) {
            Ov002_QueueSetHandOpen(self->bit, 1);
            return 0x78;
        }
        Ov002_RequestChooseHandCard(self->bit, self->id);
        return 0x7f;
    case 0x7f:
        i = data_ov002_022cf08c.replyValues[0];
        attr = Card_GetAttribute(data_ov002_022cf08c.players[self->bit & 1].hand[i].id);
        Ov002_QueueRemoveFromPlayByHandCopy(self->bit, &data_ov002_022cf08c.players[self->bit & 1].hand[i], 0);
        Ov002_QueueSetSlotCounter(self->bit, self->row, attr);
        return 0;
    case 0x78:
        Ov002_RequestCardPrompt(1 - self->bit, self->id);
        return 0x77;
    case 0x77:
        Ov002_QueueSetHandOpen(self->bit, 0);
        return 0;
    }
    return 0;
}
