#include "../game/ov002_ai.h"

extern int Ov002_AiShouldKeepCard(int player, int priority, int id);
extern int Ov002_AiIsPriorityCard(int id, int excludeConditional);

int Ov002_AiShouldRecoverPriorityCard(Ov002Effect *effect) {
    int i;
    unsigned int id;

    i = 0;
    if (i < DUEL.players[effect->player & 1].handCount) {
        do {
            id = DUEL.players[effect->player & 1].hand[i].id;
            if (Ov002_AiShouldKeepCard(effect->player, 1, (unsigned short)id)) {
                return 0;
            }
            if (Ov002_AiIsPriorityCard(id, 0)) {
                return 0;
            }
            i++;
        } while (i < DUEL.players[effect->player & 1].handCount);
    }
    i = 0;
    if (i < DUEL.players[effect->player & 1].graveCount) {
        do {
            id = DUEL.players[effect->player & 1].grave[i].id;
            if (Ov002_AiIsPriorityCard(id, 0)) {
                return 1;
            }
            i++;
        } while (i < DUEL.players[effect->player & 1].graveCount);
    }
    return 0;
}
