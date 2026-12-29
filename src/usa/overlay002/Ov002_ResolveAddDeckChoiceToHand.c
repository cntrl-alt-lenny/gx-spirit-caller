#include "../game/ov002_effect_steps.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveAddDeckChoiceToHand(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int player = effect->player ^ effect->swapPlayer;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if ((int)gOv002_Duel.players[effect->player & 1].deckCount == 0) {
            return 0;
        }
        if (Ov002_ListCards(player, effect->id, Ov002_GetCardListArgument(effect)) == 0) {
            Ov002_ShowPrompt(player, MSG_NOTHING_TO_ADD);
            return 0x78;
        } else {
            Ov002_ShowPrompt(player, MSG_ADD_FROM_DECK);
            return 0x7e;
        }
    case 0x7e:
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effect->id, Ov002_GetCardListArgument(effect));
        return 0x7d;
    case 0x7d:
        Ov002_AddDeckCardToHand(player, Ov002_GetChosenListCard());
        return 0x64;
    case 0x78:
        Ov002_RequestShowOtherDeck(1 - player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}
