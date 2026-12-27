#include "game/ov002_ai.h"

extern char data_ov002_022cf178[];
extern int Ov002_CountMonstersInHand(int idx);

int Ov002_AiUsesBeckoningLight(Ov002Effect *effect) {
    int handCount = *(int *)(data_ov002_022cf178 + (effect->player & 1) * (int)sizeof(Ov002Player));

    if ((unsigned int)handCount > 2) {
        return 0;
    }
    return Ov002_CountMonstersInHand(effect->player) == 0;
}
