#include "../game/ov002_effect_steps.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"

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
