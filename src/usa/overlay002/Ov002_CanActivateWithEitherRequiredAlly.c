#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFaceUpCardsOf(int player, int id);

/* Needs a face-up card 0x1433 or 0x1434, this turn's Normal Summon still unused, and no player effect
 * of Ultimate Offering. */
int Ov002_CanActivateWithEitherRequiredAlly(Ov002Effect *effect) {
    if (Ov002_CountFaceUpCardsOf(effect->player, 0x1433) != 0 ||
            Ov002_CountFaceUpCardsOf(effect->player, 0x1434) != 0) {
        if ((DUEL.players[effect->player & 1].slots[PLAYER_EFFECTS].flags >>
                    PLAYER_SUMMON_USED_BIT) & 1) {
            return 0;
        }
        return Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, ULTIMATE_OFFERING) == 0;
    }
    return 0;
}
