#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiUsesSuperConductorTyranno(Ov002Effect *effect) {
    int opponentLife = DUEL.players[(1 - effect->player) & 1].lifePoints;

    if (opponentLife <= 1000) {
        return 1;
    }
    return Ov002_AiFindPreferredTribute(effect->player, 0) >= 0;
}
