#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiRepliesWithDestructionRing(Ov002Effect *effect) {
    int ownLife = DUEL.players[effect->player & 1].lifePoints;
    int opponentLife;

    if (ownLife <= 1000) {
        return 0;
    }
    opponentLife = DUEL.players[(1 - effect->player) & 1].lifePoints;
    if (opponentLife <= 1000) {
        return 1;
    }
    return Ov002_CountMonsters(effect->player) > 2;
}
