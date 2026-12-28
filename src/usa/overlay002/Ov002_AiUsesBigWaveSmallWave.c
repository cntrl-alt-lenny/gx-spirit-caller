#include "../game/ov002_ai.h"

extern s32 Ov002_AiCompareBoards(int player);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
extern s32 Ov002_CountListableCards(int player, int card, s32 filter);

s32 Ov002_AiUsesBigWaveSmallWave(Ov002Effect *effect) {
    s32 targets;
    if (Ov002_AiCompareBoards(effect->player) >= 0) {
        return 0;
    }
    targets = Ov002_CountFittingSlots(effect);
    return targets <= Ov002_CountListableCards(effect->player, effect->id, 0);
}
