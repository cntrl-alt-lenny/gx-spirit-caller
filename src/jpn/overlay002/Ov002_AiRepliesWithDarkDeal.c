#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiRepliesWithDarkDeal(Ov002Effect *effect) {
    u32 i = 0;

    if (i < DUEL.players[effect->player & 1].handCount) {
        do {
            if (Ov002_AiPrefersDiscard(DUEL.players[effect->player & 1].hand[i].id, 0, 1)) {
                return 1;
            }
            i++;
        } while (i < DUEL.players[effect->player & 1].handCount);
    }
    return 0;
}
