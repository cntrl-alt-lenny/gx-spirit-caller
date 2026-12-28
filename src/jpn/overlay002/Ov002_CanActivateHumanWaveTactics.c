#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_DeckCount[];
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

/* Needs this card's player effect, a card in the Deck and a free zone to summon into. */
int Ov002_CanActivateHumanWaveTactics(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, effect->id) == 0)
        return 0;
    if (*(int *)(gOv002_Duel_DeckCount + (effect->player & 1) * (int)sizeof(Ov002Player)) == 0)
        return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, context);
}
