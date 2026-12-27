#include "../game/ov002_ai.h"

extern int func_ov002_0227c588(int player, int priority, int id);
extern int Card_GetDeckLimit(int id);
extern int func_ov002_02281494(int id, int excludeConditional);

int Ov002_AiUsesMagicalMallet(Ov002Effect *effect) {
    unsigned int i;
    unsigned int handCount;
    unsigned int player;
    int count = 0;

    player = effect->player;
    handCount = DUEL.players[player & 1].handCount;
    if (handCount <= 3) {
        return 0;
    }
    i = 0;
    if (i < handCount) {
        do {
            Ov002CardWord *card = &DUEL.players[player & 1].hand[i];
            if (effect->copy != COPY_AT(card)) {
                int id = card->id;
                if (func_ov002_0227c588(player, 1, id & 0xffff) == 0) {
                    int limit = Card_GetDeckLimit(id);
                    if (limit >= 3 && func_ov002_02281494(id, 0) == 0) {
                        count++;
                    }
                }
            }
            i++;
            player = effect->player;
        } while (i < DUEL.players[player & 1].handCount);
    }
    return count >= 2;
}
