#include "game/ov002_choice_ids.h"

typedef unsigned short u16;
struct Self { u16 f0; u16 bit0:1; u16 rest:15; char pad[8]; u16 fc; };
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce288;
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int *Ov002_GetChosenListCard(void);
extern int func_ov002_021d7d0c(struct Self *self, int player, int *card);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_ListCards(int player, int card, int filter);
extern void func_ov002_0226b054(int player);
int Ov002_ResolveDarkScorpionMeanaeTheThorn(struct Self *self) {
    int n = self->fc;
    switch (data_ov002_022ce288.mode) {
    case 128:
        if (Ov002_ListCards(self->bit0, self->f0, n) == 0) {
            if (n != 1) return 0;
            Ov002_ShowPrompt(self->bit0, MSG_NOTHING_TO_ADD);
            return 120;
        }
        Ov002_OpenCardList(self->bit0, LIST_CHOOSE_ONE, self->f0, n);
        return 127;
    case 127:
        if (n == 1) {
            Ov002_AddDeckCardToHand(self->bit0, Ov002_GetChosenListCard());
            return 100;
        }
        func_ov002_021d7d0c(self, self->bit0, Ov002_GetChosenListCard());
        return 0;
    case 120:
        func_ov002_0226b054(1 - self->bit0);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(self->bit0);
        return 0;
    }
    return 0;
}

