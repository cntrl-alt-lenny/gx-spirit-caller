#include "game/ov002_choice_ids.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"

/* The other player sends one card that fits the declaration to the Graveyard. If there is none,
 * that player's hand and Deck are shown. A card that cannot go to the Graveyard is removed from
 * play instead. */
int Ov002_ResolveAbyssalDesignator(Ov002Effect *effect) {
    u16 declared = (u8)effect->targets[0] | ((u8)effect->targets[1] << 8);
    int handIndex;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_ListCards(1 - effect->player, effect->id, declared) == 0) {
            return 0x78;
        }
        Ov002_RequestCardListChoice(1 - effect->player, effect->id, declared);
        return 0x7f;
    case 0x7f:
        handIndex = Ov002_FindInHand(1 - effect->player, DUEL.replyValues[1]);
        if (handIndex >= 0) {
            Ov002_SendHandCardToGrave(1 - effect->player,
                    &DUEL.players[(1 - effect->player) & 1].hand[handIndex], 1);
        } else {
            Ov002_QueueRemoveFromPlayOrSendToGrave(1 - effect->player, DUEL.replyValues[1], 1);
        }
        Ov002_QueueDeckShuffle(1 - effect->player);
        return 0;
    case 0x78:
        Ov002_QueueSetHandOpen(1 - effect->player, 1);
        return 0x77;
    case 0x77:
        Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
        return 0x76;
    case 0x76:
        Ov002_RequestShowOtherDeck(effect->player);
        return 0x75;
    case 0x75:
        Ov002_QueueSetHandOpen(1 - effect->player, 0);
        Ov002_QueueDeckShuffle(1 - effect->player);
        return 0;
    default:
        return 0;
    }
}
