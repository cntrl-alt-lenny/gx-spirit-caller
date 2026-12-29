#include "../game/ov002_effect_steps.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"

/* The opponent picks a card from their deck, which goes to the top after a shuffle. If none can be
 * picked, there is a prompt, a request to show the deck, and only the shuffle. */
int Ov002_ResolveJadeInsectWhistle(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (!Ov002_ListCards(1 - effect->player, effect->id, 0)) {
            return 0x78;
        }
        Ov002_RequestCardListChoice(1 - effect->player, effect->id, 0);
        return 0x7f;
    case 0x7f:
        Ov002_QueueDeckShuffle(1 - effect->player);
        Ov002_QueueCommand(
                (u16)(((1 - effect->player) ? DUEL_CMD_PLAYER_BIT : 0) |
                        DUEL_CMD_REORDER_DECK_CARD),
                DECK, DUEL.replyValues[1], 0);
        Ov002_QueueFlipDeckTopDisplay(1 - effect->player);
        Ov002_QueueShowTargetAtDeckTop(1 - effect->player);
        Ov002_QueueFlipDeckTopDisplay(1 - effect->player);
        return 0;
    case 0x78:
        Ov002_RequestCardPrompt(1 - effect->player, effect->id);
        return 0x77;
    case 0x77:
        Ov002_RequestShowOtherDeck(effect->player);
        return 0x76;
    case 0x76:
        Ov002_QueueDeckShuffle(1 - effect->player);
        return 0;
    default:
        return 0;
    }
}
