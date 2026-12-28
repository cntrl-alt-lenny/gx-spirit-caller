#include "../game/ov002_chain.h"

extern int Ov002_CanSlotGoToGrave(int player, int index);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_IsZoneUsable(int player, int slot);

/* This card can go to the Grave, that leaves two monster zones for Special Summons and the Deck
 * has two cards or more. */
int Ov002_CanActivateSendSelfForTwoZones(Ov002Effect *effect) {
    if (Ov002_CanSlotGoToGrave(effect->player, effect->slot) == 0) {
        return 0;
    }

    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }

    int freeZones = Ov002_CountFreeMonsterZonesFor(effect, effect->player);
    int ownZone = Ov002_IsZoneUsable(effect->player, effect->slot);
    if (freeZones + ownZone < 2) {
        return 0;
    }

    unsigned int deckCount = DUEL.players[effect->player & 1].deckCount;
    return deckCount >= 2;
}
