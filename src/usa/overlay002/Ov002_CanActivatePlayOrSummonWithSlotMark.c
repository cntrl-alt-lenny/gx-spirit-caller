#include "../game/ov002_chain.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

/* Category 0 needs an unused Normal Summon and no Ultimate Offering mark. Other categories need
 * the mark of this card on its slot, a card in the deck and what a Special Summon needs. */
int Ov002_CanActivatePlayOrSummonWithSlotMark(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->category == 0) {
        if ((SLOT(effect->player, PLAYER_EFFECTS).flags >> PLAYER_SUMMON_USED_BIT) & 1) {
            return 0;
        }
        return Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, ULTIMATE_OFFERING) == 0 ? 1 : 0;
    }
    if (Ov002_SlotHasEffect(effect->player, effect->slot, effect->id) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, context);
}
