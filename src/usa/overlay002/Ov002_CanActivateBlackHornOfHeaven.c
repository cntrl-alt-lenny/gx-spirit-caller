#include "../game/ov002_summon.h"

int Ov002_CanActivateBlackHornOfHeaven(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous) {
        return 0;
    }
    if (effect->event == RESPOND_SPECIAL_SUMMON) {
        Ov002SummonEvent *summon = (Ov002SummonEvent *)&effect->value;
        int player = summon->player;

        if ((player ^ summon->opposingSide) == effect->player) {
            return 0;
        }
        return SLOT(player, summon->slot).card.id != 0;
    }
    return 0;
}
