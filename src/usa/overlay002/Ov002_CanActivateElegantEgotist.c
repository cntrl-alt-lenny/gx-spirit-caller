#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_field_counts.h"

/* Needs a face-up Harpie Lady (not checked for event 35), a free zone, and either a Deck or a
 * listable card. */
int Ov002_CanActivateElegantEgotist(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpCards(HARPIE_LADY) == 0) {
            return 0;
        }
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        if (Ov002_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
