#include "../game/ov002_ai.h"

extern int Ov002_AiCompareBoards(int player);
extern int Ov002_CountMonstersWithFilters(unsigned int side, int, int);

int Ov002_AiRepliesWithTheRegulationOfTribe(Ov002Effect *effect) {
    if (DUEL.turnPlayer == 1 - effect->player && DUEL.phase == 0) {
        if (Ov002_AiCompareBoards(effect->player) <= 0) {
            if (Ov002_CountMonstersWithFilters(1 - effect->player, 1, 1)) {
                return 1;
            }
        }
        return 0;
    }
    return 0;
}
