#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int Card_IsAncientGear(int id);
extern int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, Ov002Effect *unusedContext);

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
