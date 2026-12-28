#include "../game/ov002_chain.h"
#include "../game/ov002_effect_choices.h"

extern int Ov002_CanSlotGoToGrave(int player, int index); /* may the card go to the grave? */
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_CanSpecialSummon(int player);

/* The source can be sent to the grave, a zone is open then, and some card in the hand can be
 * listed for the effect. */
int Ov002_CanActivateRedEyesBChick(Ov002Effect *effect) {
    unsigned int i;

    if (Ov002_CanSlotGoToGrave(effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZonesFor(effect, effect->player) == 0) {
        if (Ov002_IsZoneUsable(effect->player, effect->slot) == 0) {
            return 0;
        }
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    i = 0;
    if (i < DUEL.players[effect->player & 1].handCount) {
        do {
            if (Ov002_CountListableCards(effect->player, effect->id, i) != 0) {
                return 1;
            }
            i++;
        } while (i < DUEL.players[effect->player & 1].handCount);
    }
    return 0;
}
