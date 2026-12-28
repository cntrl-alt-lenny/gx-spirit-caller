#include "../game/ov002_effect_steps.h"

extern int Ov002_CanSlotGoToGrave(int player, int index);
extern int Ov002_CanSpecialSummon(int player);

/* Each choice count selects another slot test. A failed test leaves that count in place. */
int Ov002_CanActivateSendThreeKindsForSummon(Ov002Effect *effect) {
    int savedCount;

    if (Ov002_CanSlotGoToGrave(effect->player, effect->slot) == 0) {
        return 0;
    }
    savedCount = effect->choiceCount;
    effect->choiceCount = 0;
    if (Ov002_CountFittingSlots(effect) == 0) {
        return 0;
    }
    effect->choiceCount = 1;
    if (Ov002_CountFittingSlots(effect) == 0) {
        return 0;
    }
    effect->choiceCount = 2;
    if (Ov002_CountFittingSlots(effect) == 0) {
        return 0;
    }
    effect->choiceCount = savedCount;
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        if (Ov002_CountListableCards(effect->player, effect->id,
                Ov002_GetCardListArgument(effect)) == 0) {
            return 0;
        }
    }
    return 2;
}

