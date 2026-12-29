#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

extern int Card_GetDeckLimit(int id);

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
                if (Ov002_AiShouldKeepCard(player, 1, id & 0xffff) == 0) {
                    int limit = Card_GetDeckLimit(id);
                    if (limit >= 3 && Ov002_AiIsPriorityCard(id, 0) == 0) {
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
