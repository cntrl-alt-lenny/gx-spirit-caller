#include "../game/ov002_ai.h"
#include "../game/ov002_card_search.h"

int Ov002_AiUsesBeckoningLight(Ov002Effect *effect) {
    int handCount = (int)gOv002_Duel.players[effect->player & 1].handCount;

    if ((unsigned int)handCount > 2) {
        return 0;
    }
    return Ov002_CountMonstersInHand(effect->player) == 0;
}
