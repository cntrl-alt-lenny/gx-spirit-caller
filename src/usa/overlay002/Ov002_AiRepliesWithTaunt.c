#include "../game/ov002_ai.h"

extern int Ov002_AiCompareBoards(unsigned int player);
extern int Ov002_CountMonsters(int bit);

int Ov002_AiRepliesWithTaunt(Ov002Effect *effect) {
    if (Ov002_AiCompareBoards(effect->player) < 0) {
        return 0;
    }
    return Ov002_CountMonsters(effect->player) > 1;
}
