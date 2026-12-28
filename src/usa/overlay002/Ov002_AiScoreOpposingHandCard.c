#include "../game/ov002_ai.h"

extern int Card_GetDeckLimit(int id);
extern int Ov002_AiIsPriorityCard(int id, int excludeConditional);

int Ov002_AiScoreOpposingHandCard(int player, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;
    int limit = Card_GetDeckLimit(id);
    int priority = Ov002_AiIsPriorityCard(id, 0);

    return (3 - limit) + priority;
}
