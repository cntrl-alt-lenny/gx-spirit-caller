#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_field_counts.h"

extern int Card_IsAncientGear(int id);

/* Needs a card in the deck and, except for event 35, a face-up Ancient Gear monster and the discard. */
int Ov002_CanActivateAncientGearDrill(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpMonstersWhere(effect->player, Card_IsAncientGear) == 0) {
            return 0;
        }
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        return 0;
    }
    return Ov002_CanActivateWithDiscardCost(effect, context);
}
