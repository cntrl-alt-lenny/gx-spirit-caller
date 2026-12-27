#include "../game/ov002_ai.h"

s32 Ov002_AiUsesBurningLand(Ov002Effect *effect) {
    u32 side = effect->player;

    if (DUEL.players[(1 - side) & 1].lifePoints <= 500) {
        return 1;
    }
    return DUEL.players[side & 1].lifePoints > 1500;
}
