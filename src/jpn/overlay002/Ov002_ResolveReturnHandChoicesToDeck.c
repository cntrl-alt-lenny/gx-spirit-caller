#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_selection.h"

/* Offers to return a hand card to the Deck, again and again until the player says no or the hand is
 * empty. The computer returns none. */
int Ov002_ResolveReturnHandChoicesToDeck(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (DUEL.players[effect->player & 1].handCount == 0) {
            return 0;
        }
        Ov002_AskYesNo(0x1e);
        return 0x7f;
    case 0x7f:
        if (DUEL.dialogResult == 0) {
            return 0;
        }
        Ov002_StartKind7LocalSelection(Ov002_GetOwnHandAction);
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_QueueMoveCopyHandToDeck(effect->player, DUEL.selectedIndex, 0);
        }
        return RESOLVE_BEGIN;
    }
    return 0;
}
