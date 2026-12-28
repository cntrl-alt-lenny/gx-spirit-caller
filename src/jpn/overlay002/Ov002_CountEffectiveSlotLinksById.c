#include "../game/ov002_effects.h"

extern int Ov002_GetSpellImmunityMask(int player, int slot);
extern int Ov002_GetTrapImmunityMask(int player, int slot);

int Ov002_CountEffectiveSlotLinksById(int player, int slot, int sourceId) {
    int spellMask = Ov002_GetSpellImmunityMask(player, slot);
    int trapMask = Ov002_GetTrapImmunityMask(player, slot);

    return Ov002_CountMatchingLinks(
            player, CHAIN(PLAYER_OFFSET(player), slot), sourceId, 1, spellMask, trapMask);
}
