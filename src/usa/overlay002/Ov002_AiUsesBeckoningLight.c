#include "../game/ov002_ai.h"

extern char gOv002_HandCounts[];
extern int Ov002_CountMonstersInHand(int player);

int Ov002_AiUsesBeckoningLight(Ov002Effect *effect) {
    int handCount = *(int *)(gOv002_HandCounts + (effect->player & 1) * (int)sizeof(Ov002Player));

    if ((unsigned int)handCount > 2) {
        return 0;
    }
    return Ov002_CountMonstersInHand(effect->player) == 0;
}
