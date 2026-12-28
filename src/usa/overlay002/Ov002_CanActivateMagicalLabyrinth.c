#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CountFreeMonsterZonesUncapped(int self);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_CanSpecialSummon(int player);

/* The equipped monster is tributed for a summon from the deck. With no free zone, its own zone
 * must be on the acting side and usable. */
int Ov002_CanActivateMagicalLabyrinth(Ov002Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;
    int equipped = Ov002_GetEquippedSlot(effect->player, effect->slot);
    int equippedPlayer, equippedSlot;

    if (equipped == NO_LINK) {
        return 0;
    }
    equippedPlayer = equipped & 0xff;
    equippedSlot = (equipped >> 8) & 0xff;

    if (Ov002_CanTribute(player, equippedPlayer, equippedSlot) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZonesUncapped(player) == 0) {
        if (equippedPlayer != player || Ov002_IsZoneUsable(equippedPlayer, equippedSlot) == 0) {
            return 0;
        }
    }
    if (Ov002_CanSpecialSummon(player) == 0) {
        return 0;
    }
    return DUEL.players[player & 1].deckCount != 0;
}
