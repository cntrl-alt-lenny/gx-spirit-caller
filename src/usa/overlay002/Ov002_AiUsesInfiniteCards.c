#include "../game/ov002_ai.h"

int Ov002_AiUsesInfiniteCards(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiAcceptsFieldDuplicate(effect, previous) != 0) {
        if (gOv002_Duel.players[effect->player & 1].handCount > 5) {
            return 1;
        }
    }
    return 0;
}
