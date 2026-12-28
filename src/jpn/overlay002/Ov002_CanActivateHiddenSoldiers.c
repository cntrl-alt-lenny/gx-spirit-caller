#include "../game/ov002_summon.h"
#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CountListableCards(int player, int card, int filter);

/* After the opponent's Normal or Flip Summon: needs a hand card that can be listed. */
int Ov002_CanActivateHiddenSoldiers(Ov002Effect *effect, Ov002Effect *context) {
    u32 i;

    if (effect->event == EVENT_NORMAL_SUMMON || effect->event == EVENT_FLIP_SUMMON) {
        if (((Ov002SummonEvent *)&effect->value)->player == effect->player) {
            return 0;
        }
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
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
    }
    return 0;
}
