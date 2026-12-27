#include "../game/ov002_ai.h"

extern int Card_GetDeckLimit(int id);
extern int func_ov002_02281494(int id, int excludeConditional);

int Ov002_AiScoreOpposingHandCard(int player, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;
    int limit = Card_GetDeckLimit(id);
    int priority = func_ov002_02281494(id, 0);

    return (3 - limit) + priority;
}
