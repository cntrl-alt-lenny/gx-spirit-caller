#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesAmazonArcher(Ov002Effect *effect) {
    int opponentLife = DUEL.players[(1 - effect->player) & 1].lifePoints;

    if (opponentLife <= 1200) {
        return 1;
    }
    return Ov002_CountMonsters(effect->player) > 2;
}
