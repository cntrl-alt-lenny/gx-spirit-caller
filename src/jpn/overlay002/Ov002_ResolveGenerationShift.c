#include "../game/ov002_duel.h"

struct node { u16 id; u16 side:1; u16 rest:15; char pad[6]; u16 card; };
struct state { char pad[0x5a8]; int state; };
extern struct state data_ov002_022ce1a8;

extern int Card_GetDeckLimit(int id);
extern int Card_IsFusion(int unused0);
extern int Card_IsToken(int unused0);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_CountOwnedOnFieldAndInGrave(int a, int b);
extern int Ov002_AddDeckCardToHand(int a, int b);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int func_ov002_0220e428(void *self);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int func_ov002_0223f5dc(struct node *self);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
int Ov002_ResolveGenerationShift(struct node *self) {
    switch (data_ov002_022ce1a8.state) {
    case 128: {
        int val, hi; unsigned char lo;
        if (func_ov002_0220e428(self) == 0) return 0;
        val = Ov002_GetTargetSlot(self, 0);
        lo = val & 0xff;
        hi = (((u16)val) >> 8) & 0xff;
        self->card = data_ov002_022cf08c.players[lo & 1].slots[hi].card.id;
        if (Card_IsFusion(self->card) != 0) return 0;
        if (Card_IsToken(self->card) != 0) return 0;
        return 127;
    }
    case 127: {
        int val = func_ov002_0223f5dc(self);
        if (Ov002_ListCards(self->side, self->id, val) == 0) {
            func_ov002_021ae320(self->side, 0x15);
            return 120;
        } else {
            func_ov002_021ae320(self->side, 0x33);
            return 126;
        }
    }
    case 126: {
        int val = func_ov002_0223f5dc(self);
        Ov002_OpenCardList(self->side, 6, self->id, val);
        return 125;
    }
    case 125: {
        int *val = Ov002_GetChosenListCard();
        Ov002_AddDeckCardToHand(self->side, (int)val);
        return 100;
    }
    case 120: {
        int count = Ov002_CountOwnedOnFieldAndInGrave(self->side, self->card);
        if (count < Card_GetDeckLimit(self->card)) func_ov002_0226af64(1 - self->side);
        return 100;
    }
    case 100:
        Ov002_QueueDeckShuffle(self->side);
        return 0;
    default: return 0;
    }
}
