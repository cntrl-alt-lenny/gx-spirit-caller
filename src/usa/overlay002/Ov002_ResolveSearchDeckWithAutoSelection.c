#include "../game/ov002_effect_steps.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveSearchDeckWithAutoSelection(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_ListCards(effect->player, effect->id, 0)) {
            return 127;
        }
        Ov002_ShowPrompt(effect->player, MSG_NOTHING_TO_ADD);
        return 120;
    case 127:
        if (effect->id == BIRDFACE) {
            Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        } else {
            Ov002_SetChosenListIndex(0);
        }
        return 126;
    case 126:
        Ov002_AddDeckCardToHand(effect->player, Ov002_GetChosenListCard());
        return 100;
    case 120:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    default:
        return 0;
    }
}
