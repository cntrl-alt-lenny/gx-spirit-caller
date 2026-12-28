#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);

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
