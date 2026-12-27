#include "../game/ov002_ai.h"

extern int func_ov002_0227c588(unsigned int player, int priority, int id);
extern int func_ov002_02281494(unsigned int id, int excludeConditional);

int Ov002_AiShouldRecoverPriorityCard(Ov002Effect *effect) {
    int i;
    unsigned int id;

    i = 0;
    if (i < DUEL.players[effect->player & 1].handCount) {
        do {
            id = DUEL.players[effect->player & 1].hand[i].id;
            if (func_ov002_0227c588(effect->player, 1, (unsigned short)id)) {
                return 0;
            }
            if (func_ov002_02281494(id, 0)) {
                return 0;
            }
            i++;
        } while (i < DUEL.players[effect->player & 1].handCount);
    }
    i = 0;
    if (i < DUEL.players[effect->player & 1].graveCount) {
        do {
            id = DUEL.players[effect->player & 1].grave[i].id;
            if (func_ov002_02281494(id, 0)) {
                return 1;
            }
            i++;
        } while (i < DUEL.players[effect->player & 1].graveCount);
    }
    return 0;
}
