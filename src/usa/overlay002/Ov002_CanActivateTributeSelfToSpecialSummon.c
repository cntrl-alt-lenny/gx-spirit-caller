#include "../game/ov002_effect_steps.h"

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_IsZoneUsable(int player, int slot);

/* With an empty deck there must be a listable card elsewhere. A Blue-Eyes attack this turn rules
 * the effect out. The zone that the tribute leaves free counts on the acting player's own side. */
int Ov002_CanActivateTributeSelfToSpecialSummon(Ov002Effect *effect, Ov002Effect *unusedContext) {
    int actingPlayer = effect->player ^ effect->swapPlayer;

    if (Ov002_CanSpecialSummon(actingPlayer) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        int filter = Ov002_GetCardListArgument(effect);

        if (Ov002_CountListableCards(effect->player, effect->id, filter) == 0) {
            return 0;
        }
    }
    if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, EFFECT_KEY_BLUE_EYES_ATTACK) != 0) {
        return 0;
    }
    if (Ov002_CanTribute(actingPlayer, effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZonesFor(effect, actingPlayer) != 0 ||
            (actingPlayer == effect->player &&
            Ov002_IsZoneUsable(effect->player, effect->slot) != 0)) {
        return 1;
    }
    return 0;
}
