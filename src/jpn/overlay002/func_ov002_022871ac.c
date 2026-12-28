#include "../game/ov002_ai.h"

int Ov002_AiHasNewOpposingSetAtEnd(Ov002Effect *effect) {
    if (DUEL.phase == 5) {
        int i;
        for (i = 5; i <= FIELD_SLOT; i++) {
            if (DUEL.players[(1 - effect->player) & 1].slots[i].card.id) {
                if ((DUEL.players[(1 - effect->player) & 1].slots[i].flags >> 20) & 1) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
