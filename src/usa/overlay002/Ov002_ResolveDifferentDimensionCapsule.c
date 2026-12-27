#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Self { u16 id; u16 bit:1; u16 slot:5; u16 rest:10; u16 flags:6; u16 value:9; u16 spare:1; };

extern struct { char pad[0x5a8]; int state; } data_ov002_022ce1a8;
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_QueueRemoveFromPlayByDeckCopy(int player, int copy, int flags);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_ListCards(int player, int card, int filter);
int Ov002_ResolveDifferentDimensionCapsule(struct Self *self) {
    Ov002CardWord *p;
    unsigned int value;
    Ov002CardWord *q;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_ListCards(self->bit, self->id, 0) == 0) {
            *(u16 *)((char *)self + 4) |= 8;
            return 0;
        }
        Ov002_ShowPrompt(self->bit, MSG_LIST_TARGET);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(self->bit, LIST_CHOOSE_ONE, self->id, 0);
        return 0x7e;
    case 0x7e:
        p = (Ov002CardWord *)Ov002_GetChosenListCard();
        value = ((Ov002CardWord *)Ov002_GetChosenListCard())->index * 2 + p->player;
        Ov002_QueueRemoveFromPlayByDeckCopy(self->bit, value, 0x80);
        q = &data_ov002_022cf08c.players[self->bit & 1].slots[self->slot].card;
        if (q->index * 2 + q->player == self->value)
            Ov002_QueueAddSlotEffect(self->bit, self->slot, self->id, 3, (u16)value);
        Ov002_QueueDeckShuffle(self->bit);
        return 0;
    }
    return 0;
}
