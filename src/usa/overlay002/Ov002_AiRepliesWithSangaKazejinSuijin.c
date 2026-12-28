#include "../game/ov002_ai.h"

int Ov002_AiRepliesWithSangaKazejinSuijin(Ov002Effect *effect) {
    u16 *stats = (u16 *)&effect->value;
    int opponent = 1 - effect->player;
    int lifePoints = DUEL.players[opponent & 1].lifePoints;

    if ((int)stats[1] >= lifePoints) {
        return 1;
    }
    return stats[0] >= stats[1];
}
