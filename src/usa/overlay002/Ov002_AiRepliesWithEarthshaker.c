#include "../game/ov002_ai.h"

extern unsigned int Card_GetAttribute(int id);

int Ov002_AiRepliesWithEarthshaker(Ov002Effect *effect) {
    int i;
    int previous = 0;
    int id;

    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        id = DUEL.players[(1 - effect->player) & 1].slots[i].card.id;
        if (id && DUEL.players[(1 - effect->player) & 1].slots[i].faceUp &&
                previous != Card_GetAttribute(id) && (int)Card_GetAttribute(id) <= 6) {
            if (previous != 0) {
                return 1;
            }
            previous = Card_GetAttribute(id);
        }
    }
    return 0;
}
