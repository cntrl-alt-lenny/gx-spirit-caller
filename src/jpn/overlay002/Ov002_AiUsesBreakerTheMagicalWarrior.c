#include "../game/ov002_ai.h"

extern int Ov002_AiHasFittingOpposingSlot(Ov002Effect *effect, Ov002Effect *);
extern int Ov002_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown,
        int includeFieldZone);

int Ov002_AiUsesBreakerTheMagicalWarrior(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiHasFittingOpposingSlot(effect, previous) != 0) {
        return Ov002_CountSpellsAndTrapsWithFilters(1 - effect->player, 1, 0, 1) > 0;
    }
    return 0;
}
