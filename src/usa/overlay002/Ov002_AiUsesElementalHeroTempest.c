#include "../game/ov002_ai.h"

extern int Ov002_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown,
        int includeFieldZone);

int Ov002_AiUsesElementalHeroTempest(Ov002Effect *effect) {
    return Ov002_CountSpellsAndTrapsWithFilters(effect->player, 0, 1, 0) > 0;
}
