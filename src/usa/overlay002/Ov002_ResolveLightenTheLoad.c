#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

/* Returns a chosen hand card to the Deck, shuffles and draws one card. */
int Ov002_ResolveLightenTheLoad(Ov002Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;
    unsigned i;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        i = 0;
        if (i < DUEL.players[player & 1].handCount) {
            do {
                if (Ov002_ListCards(player, effect->id, i)) {
                    return 0x7f;
                }
                i++;
            } while (i < DUEL.players[player & 1].handCount);
        }
        return 0;
    case 0x7f:
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(player, effect->id, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_ShowPrompt(player, 0x1f);
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        }
        return 0x7e;
    case 0x7e:
        if (!Ov002_IsTargetPicked()) {
            return 0x7f;
        }
        EFFECTS.targetIndex = DUEL.selectedIndex;
        return 0x7d;
    case 0x7d: {
        int index = EFFECTS.targetIndex;
        Ov002CardWord *card = &DUEL.players[player & 1].hand[index];
        int copy = COPY_AT(card);

        Ov002_QueueShowHandCard(player, copy);
        Ov002_QueueMoveCopyHandToDeck(player, index, 1);
        Ov002_QueueDeckShuffle(copy & 1);
        return 0x7c;
    }
    case 0x7c:
        Ov002_QueueSetPlayerFlag(player, 2, 0);
        Ov002_QueueEffectDraw(player, 1);
        return 0;
    }
    return 0;
}
