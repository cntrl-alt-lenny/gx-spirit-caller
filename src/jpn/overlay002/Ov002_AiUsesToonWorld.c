#include "../game/ov002_ai.h"

extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);
extern int Card_IsToon(int id);

int Ov002_AiUsesToonWorld(Ov002Effect *effect, Ov002Effect *previous) {
    unsigned int i;

    if (Ov002_AiAcceptsFieldDuplicate(effect, previous) == 0) {
        return 0;
    }
    i = 0;
    if (i < DUEL.players[effect->player & 1].handCount) {
        do {
            Ov002CardWord *entry = &DUEL.players[effect->player & 1].hand[i];
            if (Card_IsToon(entry->id) != 0) {
                return 1;
            }
            i++;
        } while (i < DUEL.players[effect->player & 1].handCount);
    }
    return 0;
}
