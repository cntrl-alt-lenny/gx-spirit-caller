#include "game/ov002_choice_ids.h"

struct Self {
    unsigned short f0;
    struct { unsigned short bit0:1; unsigned short rest:15; } f2;
};
struct State { char pad[0x5a8]; int state; };
struct Word { unsigned int pad:13; unsigned int bit:1; unsigned int pad2:8; unsigned int value:8; unsigned int top:2; };
extern struct State gOv002_Chain;
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
struct Ov002CardWord;
extern struct Ov002CardWord *Ov002_GetChosenListCard(void);
extern void Ov002_QueueRemoveFromPlayByDeckCopy(int player, int copy, int flags);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern void Ov002_QueueDeckShuffle(int player);
int Ov002_ResolveSealedGoldCoffer(struct Self *self) {
    struct Word *p;
    unsigned int v;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_ListCards(self->f2.bit0, self->f0, 0) == 0) return 0;
        Ov002_ShowPrompt(self->f2.bit0, MSG_LIST_TARGET);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(self->f2.bit0, LIST_CHOOSE_ONE, self->f0, 0);
        return 0x7e;
    case 0x7e:
        p = (struct Word *)Ov002_GetChosenListCard();
        v = ((struct Word *)Ov002_GetChosenListCard())->value * 2 + p->bit;
        Ov002_QueueRemoveFromPlayByDeckCopy(self->f2.bit0, v, 0);
        Ov002_AddPlayerEffect(self->f2.bit0, self->f0, 0x41, (unsigned short)v);
        Ov002_QueueDeckShuffle(self->f2.bit0);
        return 0;
    default:
        return 0;
    }
}
