#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct node { u16 id; u16 side:1; u16 rest:15; char pad[6]; u16 card; };
struct state { char pad[0x5a8]; int state; };
extern struct state data_ov002_022ce1a8;

extern int Card_GetDeckLimit(int id);
extern int Card_IsFusion(int id);
extern int Card_IsToken(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_CountOwnedOnFieldAndInGrave(int player, int id);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_TryDestroyFirstTarget(void *self);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_GetCardListArgument(struct node *self);
extern int Ov002_ListCards(int player, int card, int filter);
extern void func_ov002_0226af64(int player);
int Ov002_ResolveGenerationShift(struct node *self) {
    switch (data_ov002_022ce1a8.state) {
    case 128: {
        int val, hi; unsigned char lo;
        if (Ov002_TryDestroyFirstTarget(self) == 0) return 0;
        val = Ov002_GetTargetSlot(self, 0);
        lo = val & 0xff;
        hi = (((u16)val) >> 8) & 0xff;
        self->card = data_ov002_022cf08c.players[lo & 1].slots[hi].card.id;
        if (Card_IsFusion(self->card) != 0) return 0;
        if (Card_IsToken(self->card) != 0) return 0;
        return 127;
    }
    case 127: {
        int val = Ov002_GetCardListArgument(self);
        if (Ov002_ListCards(self->side, self->id, val) == 0) {
            Ov002_ShowPrompt(self->side, MSG_NOTHING_TO_ADD);
            return 120;
        } else {
            Ov002_ShowPrompt(self->side, MSG_ADD_FROM_DECK);
            return 126;
        }
    }
    case 126: {
        int val = Ov002_GetCardListArgument(self);
        Ov002_OpenCardList(self->side, LIST_CHOOSE_ONE, self->id, val);
        return 125;
    }
    case 125: {
        int *val = Ov002_GetChosenListCard();
        Ov002_AddDeckCardToHand(self->side, val);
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
