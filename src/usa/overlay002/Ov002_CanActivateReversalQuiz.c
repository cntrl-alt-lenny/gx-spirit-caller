#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"

/* Needs a card in the Deck. Except for the Spell/Trap table event, a player with another card in hand
 * or any card on the field must also pass one general test for monsters going to the Graveyard. */
int Ov002_CanActivateReversalQuiz(Ov002Effect *effect) {
    int player = effect->player & 1;
    if (gOv002_Duel.players[player].deckCount == 0) {
        return 0;
    }
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE &&
            (Ov002_CountHandExceptSource(effect, effect->player) != 0 ||
                    Ov002_CountFieldCardsIncludingBattle(effect->player) != 0) &&
            Ov002_GoesToGraveByOwnerAndKind(effect->player, 1) == 0) {
        return 0;
    }
    return 1;
}
