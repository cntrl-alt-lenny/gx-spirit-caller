#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"

extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern void Ov002_QueueRemoveFromPlayByDeckCopy(int player, int copy, int flags);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_QueueDeckShuffle(int player);

int Ov002_ResolveSealedGoldCoffer(Ov002Effect *self) {
    Ov002CardWord *card;
    unsigned int copy;
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_ListCards(self->player, self->id, 0) == 0) {
            return 0;
        }
        Ov002_ShowPrompt(self->player, MSG_LIST_TARGET);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(self->player, LIST_CHOOSE_ONE, self->id, 0);
        return 0x7e;
    case 0x7e:
        card = Ov002_GetChosenListCard();
        copy = (Ov002_GetChosenListCard())->index * 2 + card->player;
        Ov002_QueueRemoveFromPlayByDeckCopy(self->player, copy, 0);
        Ov002_AddPlayerEffect(self->player, self->id, 0x41, (unsigned short)copy);
        Ov002_QueueDeckShuffle(self->player);
        return 0;
    default:
        return 0;
    }
}
