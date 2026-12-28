#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

/* The copy must be in the Graveyard after destruction by battle, with no effect of this id
 * and copy on the player, and the other player must hold a card. */
int Ov002_CanActivateHelpoemer(Ov002Effect *effect) {
    int graveIndex = Ov002_FindInGrave(effect->player, effect->copy);
    u32 player;

    if (graveIndex < 0) {
        return 0;
    }
    player = effect->player;
    if (!DUEL.players[player & 1].grave[graveIndex].battleDestructionMark) {
        return 0;
    }
    if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, effect->id, effect->copy) != 0) {
        return 0;
    }
    return DUEL.players[(1 - effect->player) & 1].handCount != 0;
}
