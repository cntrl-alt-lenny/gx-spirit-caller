#include "../game/ov002_ai.h"

int Ov002_AiPickHandCardByScore(int player, Ov002AiFilter filter, Ov002AiScore score) {
    unsigned int index;
    int bestIndex;
    int bestScore;

    bestIndex = -1;
    bestScore = 0;
    index = 0;
    if (index < DUEL.players[player & 1].handCount) {
        do {
            if (filter(player, HAND, index)) {
                int value = score(player, index);
                if (value > bestScore) {
                    bestScore = value;
                    bestIndex = index;
                }
            }
            index++;
        } while (index < DUEL.players[player & 1].handCount);
    }
    return bestIndex;
}
