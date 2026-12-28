#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);

/* When played (category 0) it needs a free monster zone and a card in both the Fusion Deck and the
 * deck. Otherwise its slot must have an entry for this card whose countdown has ended. */
int Ov002_CanActivateFutureFusion(Ov002Effect *effect) {
    if (effect->category == 0) {
        if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (DUEL.players[effect->player & 1].extraCount == 0) {
            return 0;
        }
        return DUEL.players[effect->player & 1].deckCount != 0;
    }
    return Ov002_SlotHasCurrentTurnEffect(effect->player, effect->slot, effect->id) != 0;
}
