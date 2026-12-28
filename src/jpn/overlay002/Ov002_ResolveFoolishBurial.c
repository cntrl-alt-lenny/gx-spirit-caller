#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int player, int copy, int opposingEffect);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_RecordEvent(int event, unsigned int details);
extern void Ov002_RequestShowOtherDeck(int player);

int Ov002_ResolveFoolishBurial(Ov002Effect *effect) {
    Ov002CardWord *card;
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
            return 0x7e;
        } else {
            Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
            return 0x7f;
        }
    case 0x7f:
        card = Ov002_GetChosenListCard();
        Ov002_QueueRemoveFromPlayOrSendToGrave(effect->player,
                Ov002_GetChosenListCard()->index * 2 + card->player, 0);
        return 0x7d;
    case 0x7e:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 0x7d;
    case 0x7d:
        Ov002_QueueDeckShuffle(effect->player);
        Ov002_RecordEvent(0x24, 0);
        return 0;
    }
    return 0;
}
