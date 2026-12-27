#include "../game/ov002_ai.h"

extern unsigned int Ov002_CountMonstersInHand(unsigned int idx);

int Ov002_AiRepliesWithAHeroEmerges(Ov002Effect *effect) {
    unsigned int n = Ov002_CountMonstersInHand(effect->player);

    return DUEL.players[effect->player & 1].handCount <= n * 2;
}
