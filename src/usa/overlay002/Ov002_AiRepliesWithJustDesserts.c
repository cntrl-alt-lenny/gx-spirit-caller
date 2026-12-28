#include "../game/ov002_ai.h"

extern int Ov002_CountMonsters(int player);

int Ov002_AiRepliesWithJustDesserts(Ov002Effect *effect) {
    int opponent = 1 - effect->player;
    int monsters = Ov002_CountMonsters(opponent);
    int lifePoints = DUEL.players[opponent & 1].lifePoints;

    if (monsters * 500 >= lifePoints) {
        return 1;
    }
    return Ov002_CountMonsters(opponent) > 1;
}
