#include "game/ov002_choice_ids.h"

typedef unsigned short u16;
struct node { u16 id; u16 side:1; u16 rest:15; char pad[6]; u16 card; };
struct Node;
struct state { char pad[0x5a8]; int state; };
struct row { unsigned int id:13; unsigned int bit:1; unsigned int pad:8; unsigned int hi:8; unsigned int rest:2; };
extern struct state data_ov002_022ce288;
extern int Card_GetDeckLimit(int id);
extern int Card_IsFusion(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountOwnedOnFieldAndInGrave(int player, int id);
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int player, int copy, int arg2);
extern void Ov002_QueueDeckShuffle(int player);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_GetCardListArgument(struct node *self);
extern int Ov002_ListCards(int player, int card, int filter);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern void func_ov002_0226b054(int player);
int Ov002_ResolveNextToBeLost(struct node *self) {
    switch (data_ov002_022ce288.state) {
    case 128: {
        int val, lo, hi;
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
            val = Ov002_GetTargetSlot(self, 0);
            lo = val & 0xff;
            hi = (((u16)val) >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot((int)self, lo, hi) != 0) {
                self->card = Ov002_GetSlotCardId(lo, hi);
                val = Ov002_GetCardListArgument(self);
                if (Ov002_ListCards(self->side, self->id, val) == 0) {
                    if (Card_IsFusion(self->card) != 0) return 0;
                    Ov002_ShowPrompt(self->side, MSG_NO_DECK_TARGET);
                    return 120;
                } else {
                    Ov002_ShowPrompt(self->side, MSG_SEND_TO_GRAVE);
                    return 126;
                }
            }
        }
        return 0;
    }
    case 126: {
        int val = Ov002_GetCardListArgument(self);
        Ov002_OpenCardList(self->side, LIST_CHOOSE_ONE, self->id, val);
        return 125;
    }
    case 125: {
        struct row *p = (struct row *)Ov002_GetChosenListCard();
        struct row *q = (struct row *)Ov002_GetChosenListCard();
        Ov002_QueueRemoveFromPlayOrSendToGrave(self->side, q->hi * 2 + p->bit, 0);
        return 100;
    }
    case 120: {
        int count = Ov002_CountOwnedOnFieldAndInGrave(self->side, self->card);
        if (count < Card_GetDeckLimit(self->card)) func_ov002_0226b054(1 - self->side);
        return 100;
    }
    case 100:
        if (Card_IsFusion(self->card) == 0) Ov002_QueueDeckShuffle(self->side);
        return 0;
    default: return 0;
    }
}
