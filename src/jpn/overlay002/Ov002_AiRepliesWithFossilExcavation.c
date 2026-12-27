#include "../game/ov002_ai.h"

extern int Ov002_AiCanPayDiscard(Ov002Effect *effect, Ov002Effect *previous);
extern unsigned int Card_GetType(int id);
extern int Card_GetAttack(int id);

int Ov002_AiRepliesWithFossilExcavation(Ov002Effect *effect, Ov002Effect *previous) {
    unsigned int i;

    if (Ov002_AiCanPayDiscard(effect, previous) == 0) {
        return 0;
    }
    i = 0;
    if (i < DUEL.players[effect->player & 1].graveCount) {
        do {
            int id = DUEL.players[effect->player & 1].grave[i].id;
            if (Card_GetType(id) == 9) {
                if (Card_GetAttack(id) >= 2500) {
                    return 1;
                }
            }
            i++;
        } while (i < DUEL.players[effect->player & 1].graveCount);
    }
    return 0;
}
