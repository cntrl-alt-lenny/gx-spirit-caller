#include "../game/ov002_effect_steps.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

/* Shuffles the deck, puts the first listed card on top and shows it for a moment. */
int Ov002_ResolveDrillBug(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
            return 0;
        }
        Ov002_QueueDeckShuffle(effect->player);
        Ov002_QueueCommand((u16)((effect->player ? DUEL_CMD_PLAYER_BIT : 0) |
                DUEL_CMD_REORDER_DECK_CARD), DECK, (u16)COPY(CARD_LIST.cards[0]), 0);
        return 0x7f;
    case 0x7f:
        Ov002_QueueFlipDeckTopDisplay(effect->player);
        Ov002_QueueWait(30);
        Ov002_QueueFlipDeckTopDisplay(effect->player);
        return 0;
    default:
        return 0;
    }
}
