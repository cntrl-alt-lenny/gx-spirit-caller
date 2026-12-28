#include "../game/ov002_chain.h"

extern int Ov002_DrawCards(int player, int count);

/* Draws one card per call, effect->value cards in all. EFFECTS.targetIndex counts those left. */
int Ov002_ResolveSuperRejuvenation(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        EFFECTS.targetIndex = effect->value;
    case 0x7f:
        if (EFFECTS.targetIndex == 0) {
            return 0;
        }
        Ov002_DrawCards(effect->player, 1);
        EFFECTS.targetIndex -= 1;
        return 0x7f;
    default:
        return 0;
    }
}
