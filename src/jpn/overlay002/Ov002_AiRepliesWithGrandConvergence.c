#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern int Ov002_AiCompareBoards(int player);

int Ov002_AiRepliesWithGrandConvergence(Ov002Effect *effect) {
    if (TURN.turnPlayer != effect->player) {
        return 0;
    }
    if ((u32)TURN.phase > STANDBY_PHASE) {
        return 0;
    }
    return Ov002_AiCompareBoards(effect->player) < 0;
}
