#include "game/ov002_choice_ids.h"

struct Self { unsigned short id; unsigned short side:1; };
extern char data_ov002_022ce288[];
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_GetChosenListArea(void);
extern int func_ov002_021d7d0c(struct Self *self, int player, int *card);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_ListCards(int player, int card, int filter);
extern void func_ov002_0226b054(int player);
int Ov002_ResolveEmblemOfDragonDestroyer(struct Self *self) {
    switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
    case 128:
        if (Ov002_ListCards(self->side, self->id, 0) == 0) {
            Ov002_ShowPrompt(self->side, MSG_NOTHING_TO_ADD);
            return 120;
        } else {
            Ov002_ShowPrompt(self->side, MSG_ADD_MONSTER);
            return 126;
        }
    case 126:
        Ov002_OpenCardList(self->side, LIST_CHOOSE_ONE, self->id, 0);
        return 125;
    case 125:
        switch (Ov002_GetChosenListArea()) {
        case 13: Ov002_AddDeckCardToHand(self->side, Ov002_GetChosenListCard()); break;
        case 14: func_ov002_021d7d0c(self, self->side, Ov002_GetChosenListCard()); break;
        }
        return 100;
    case 120:
        func_ov002_0226b054(1 - self->side);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(self->side);
        return 0;
    }
    return 0;
}

