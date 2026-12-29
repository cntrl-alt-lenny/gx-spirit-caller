#include "../game/ov002_effect_steps.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"

/* The effect's player picks a card in the hand of the player in targets[0]. It goes back to its
 * owner's deck. */
int Ov002_ResolveTheForcefulSentry(Ov002Effect *effect) {
    int handPlayer = effect->targets[0] & 1;
    int player;
    int index;
    int owner;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        player = effect->player;
        if (handPlayer == player) {
            if (DUEL.players[player & 1].handCount == 0) {
                return 0;
            }
            Ov002_RequestChooseHandCard(player, effect->id);
        } else {
            if (DUEL.players[(1 - player) & 1].handCount == 0) {
                return 0;
            }
            Ov002_RequestChooseOtherHandCard(player, effect->id, 1);
        }
        return 0x7f;
    case 0x7f: {
        Ov002CardWord *card;

        index = DUEL.replyValues[0];
        card = Ov002_GetCardWord(handPlayer, HAND, index);
        owner = card->player;
        Ov002_QueueMoveCopyHandToDeck(handPlayer, index, 1);
        Ov002_QueueDeckShuffle(owner);
        return 0x64;
    }
    default:
        return 0;
    }
}
