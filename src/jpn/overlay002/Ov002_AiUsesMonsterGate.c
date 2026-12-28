#include "../game/ov002_ai.h"

extern int Ov002_AiFindPreferredTribute(int player, int forSummon);

int Ov002_AiUsesMonsterGate(Ov002Effect *effect) {
    return Ov002_AiFindPreferredTribute(effect->player, 0) >= 0;
}
