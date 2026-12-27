#include "../game/ov002_ai.h"

extern int Ov002_CountSlotMatches(unsigned int self, unsigned int lit);
extern int Ov002_AiFindPreferredTribute(unsigned int player, unsigned int forSummon);

int Ov002_AiUsesMultiplicationOfAnts(Ov002Effect *effect) {
    if (Ov002_CountSlotMatches(effect->player, PETIT_MOTH) != 0) {
        return 0;
    }
    return Ov002_AiFindPreferredTribute(effect->player, 0) >= 0;
}
