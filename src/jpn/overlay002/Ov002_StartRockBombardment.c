#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int player, int copy, int opposingEffect);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern void Ov002_RequestShowOtherDeck(int player);

int Ov002_StartRockBombardment(Ov002Effect *self) {
    Ov002CardWord *card;
    switch (EFFECTS.startState) {
    case 0:
        if (Ov002_CountListableCards(self->player, self->id, 0) == 0) {
            Ov002_ShowPrompt(self->player, MSG_NO_DECK_TARGET);
            EFFECTS.startState = 5;
            return 0;
        }
        Ov002_OpenCardList(self->player, LIST_CHOOSE_ONE, self->id, 0);
        EFFECTS.startState++;
        return 0;
    case 1:
        card = Ov002_GetChosenListCard();
        Ov002_QueueRemoveFromPlayOrSendToGrave(self->player,
                (Ov002_GetChosenListCard())->index * 2 + card->player, 0);
        self->targets[0] = 500;
        EFFECTS.startState = 10;
        return 0;
    case 5:
        Ov002_RequestShowOtherDeck(1 - self->player);
        self->targets[0] = 0;
        EFFECTS.startState = 10;
        return 0;
    case 10:
        Ov002_QueueDeckShuffle(self->player);
        break;
    }
    return 1;
}
