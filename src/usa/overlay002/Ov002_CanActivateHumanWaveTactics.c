#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"

/* Needs this card's player effect, a card in the Deck and a free zone to summon into. */
int Ov002_CanActivateHumanWaveTactics(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, effect->id) == 0) {
        return 0;
    }
    if ((int)gOv002_Duel.players[effect->player & 1].deckCount == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, context);
}
