#include "../game/ov002_ai.h"

extern int Ov002_AiFindPreferredTribute(int player, int forSummon);

int Ov002_AiUsesSuperConductorTyranno(Ov002Effect *effect) {
    int opponentLife = DUEL.players[(1 - effect->player) & 1].lifePoints;

    if (opponentLife <= 1000) {
        return 1;
    }
    return Ov002_AiFindPreferredTribute(effect->player, 0) >= 0;
}
