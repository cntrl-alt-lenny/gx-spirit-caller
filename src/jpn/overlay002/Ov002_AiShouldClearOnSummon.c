#include "../game/ov002_ai.h"

extern int Ov002_AiHasNoOwnSummonEvent(Ov002Effect *effect);
extern int Ov002_AiCompareBoards(int player);

int Ov002_AiShouldClearOnSummon(Ov002Effect *effect) {
    if (Ov002_AiHasNoOwnSummonEvent(effect) != 0) {
        return Ov002_AiCompareBoards(effect->player) < 0;
    }
    return 0;
}
