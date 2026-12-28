#include "../game/ov002_ai.h"

extern int Ov002_CountMonsters(int player);
extern int Ov002_AiFindPreferredTribute(int player, int forSummon);
extern int Ov002_CountInHandAtOrAboveLevel(int player, int level);

int Ov002_AiRepliesWithMagicalDimension(Ov002Effect *effect) {
    if (Ov002_CountMonsters(1 - effect->player) == 0) {
        return 0;
    }
    if (Ov002_AiFindPreferredTribute(effect->player, 0) < 0) {
        return 0;
    }
    return Ov002_CountInHandAtOrAboveLevel(effect->player, 4) != 0;
}
