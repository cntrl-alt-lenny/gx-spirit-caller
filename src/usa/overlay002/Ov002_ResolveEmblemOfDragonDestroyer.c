#include "../game/ov002_effect_steps.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"

int Ov002_ResolveEmblemOfDragonDestroyer(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            Ov002_ShowPrompt(effect->player, MSG_NOTHING_TO_ADD);
            return 0x78;
        } else {
            Ov002_ShowPrompt(effect->player, MSG_ADD_MONSTER);
            return 0x7e;
        }
    case 0x7e:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        return 0x7d;
    case 0x7d:
        switch (Ov002_GetChosenListArea()) {
        case DECK:
            Ov002_AddDeckCardToHand(effect->player, Ov002_GetChosenListCard());
            break;
        case GRAVE:
            Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player, Ov002_GetChosenListCard());
            break;
        }
        return 0x64;
    case 0x78:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
