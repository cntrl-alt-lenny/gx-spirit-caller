#include "game/ov002_effect.h"
#include "game/ov002_turn.h"
#include "game/ov002_duel.h"
#include "ov002_core.h"
#include "game/ov002_card_search.h"

/* In the End Phase the player needs a card in the Graveyard that may be removed. Any other event
 * is always accepted. */
int Ov002_CanActivateEndPhaseGraveRemoval(Ov002Effect *effect) {
    if (effect->event == EVENT_END_PHASE) {
        if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
            return 0;
        }
        if ((int)gOv002_Duel.players[effect->player & 1].graveCount == 0) {
            return 0;
        }
    }
    return 1;
}
